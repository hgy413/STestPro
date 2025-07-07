#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;
class chetoDebugTransform {
public:
    chetoDebugTransform(chetoDebug *debug);

    void hook() const;
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
}; 