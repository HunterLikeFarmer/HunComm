#pragma once

#include <unistd.h>
#include <sys/syscall.h>

namespace CurretThread 
{
    // __thread means this variable is local to a thread. It is per-thread only variable
    // It will be stored into Thread-Local-Storage (TLS, .tdata, .tbss), instead of .data or .text. 
    extern __thread int t_cachedTid;

    void cacheTid();

    inline int tid() {
        if (__builtin_expect(t_cachedTid == 0, 0)) // __builtin_expect 是一种底层优化 此语句意思是如果还未获取tid 进入if 通过cacheTid()系统调用获取tid
        {
            cacheTid();
        }
        return t_cachedTid;

    }

}