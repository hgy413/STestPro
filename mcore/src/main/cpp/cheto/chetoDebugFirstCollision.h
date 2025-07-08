#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;
class chetoDebugFirstCollision {
public:
    chetoDebugFirstCollision(chetoDebug *debug);

    void hook() const;
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
}; 