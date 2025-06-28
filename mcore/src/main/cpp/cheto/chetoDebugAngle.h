#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;

class chetoDebugAngle {
public:
    chetoDebugAngle(chetoDebug *debug);

    void hook() const;
    
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
};


