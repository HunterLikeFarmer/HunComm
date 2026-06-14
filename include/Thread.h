#pragma once

#include <functional>
#include <thread>
#include <memory>
#include <unistd.h>
#include <string>
#include <atomic>

#include "noncopyable.h"
// The main purpose of the class is to delay execution from creation
// In C++ Thread, the moment this line finishes, the thread is active and running!
// std::thread t1(print_message); There is no t1.start.

class Thread : noncopyable 
{
    public:
    // Separate execution from creation
        using ThreadFunc = std::function<void()>;

        explicit Thread(ThreadFunc, const std::string &name = std::string());

        ~Thread();

        void start();
        void join();
        bool started() {
            return started_;
        }
        pid_t tid() const {
            return tid_;
        }
        const std::string& name() const {
            return name_;
        }
        // Static function. Useful for the whole class to monitor how many thread instances have been created
        static int numCreated() {
            return numCreated_;
        }


    private:
        void setDefaultname();

        bool joined_;
        bool started_;
        pid_t tid_;
        std::string name_;

        // Used to monitor how many Threads have been created.
        // atomic_int can make sure that the number of thread created will not be messed by multi-thread activities
        static std::atomic_int numCreated_;

        ThreadFunc func_;

        // 1. RAII. Compiler will recycle the memory so no leak when exeception happens or program ends.
        // 2. Many pointers can point to the same heap memory. Easier to pass the ownership to a global queue to clean up when system shuts down
        std::shared_ptr<std::thread> thread_;

};