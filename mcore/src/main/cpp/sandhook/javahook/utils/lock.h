//
// Created by SwiftGan on 2019/1/21.
//

#ifndef SANDHOOK_LOCK_H
#define SANDHOOK_LOCK_H

#include "mutex"
#include "../includes/hide_api.h"

namespace SandHook {

    class AutoLock {
    public:
        inline AutoLock(std::mutex& mutex) : mLock(mutex)  { mLock.lock(); }
        inline AutoLock(std::mutex* mutex) : mLock(*mutex) { mLock.lock(); }
        inline ~AutoLock() { mLock.unlock(); }
    private:
        std::mutex& mLock;
    };

    class StopTheWorld {
    public:
        inline StopTheWorld()  {
            gSSAHandle = malloc(64);
            suspendVM(gSSAHandle);
        }
        inline ~StopTheWorld() {
            resumeVM(gSSAHandle);
            free(gSSAHandle);
            gSSAHandle = nullptr;
        }

    private:
        void *gSSAHandle = nullptr;
    };

}

#endif //SANDHOOK_LOCK_H
