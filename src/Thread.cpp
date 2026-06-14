#include "Thread.h"
#include "CurrentThread.h"

#include <semaphore.h>

std::atomic_int Thread::numCreated_(0);

Thread::Thread(ThreadFunc func, const std::string& name): started_(false), joined_(false), tid_(0), func_(std::move(func)), name_(name) {
    setDefaultname();
}

Thread::~Thread() {
    if (started && !joined_) {
        thread_ -> detach();
    }
}

void Thread::start() {
    started_ = true;
    sem_t sem;
    sem_init(&sem, false, 0);
    // start the thread

    thread_ = std::shared_ptr<std::thread>(
        // Here, we create a new thread just to execute the function (separate the thread creation and thread execution)
        // When C++ thread is created, they are directly executed
        new std::thread([&]() {
            tid_ = CurretThread::tid();
            sem_post(&sem);
            func_();
        })
    );

    // We have to wait here for the sem_post to finish in order to obtain the tid_;
    sem_wait(&sem);
}

void Thread::join() {
    joined_ = true;
    thread_->join();
}

void Thread::setDefaultname() {
    int num = ++numCreated_;
    if (name_.empty()) {
        char buf[32] = {0};
        // atomic_int so that the increment won't be affected by multi-threading. Usually used for naming
        snprintf(buf, sizeof(buf), "Thread%d", num);
        name_ = buf;
    }
}