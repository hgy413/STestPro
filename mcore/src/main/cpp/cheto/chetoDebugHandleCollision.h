#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;

class chetoDebugHandleCollision {
public:
    chetoDebugHandleCollision(chetoDebug *debug);

    void hook() const;

public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
};
