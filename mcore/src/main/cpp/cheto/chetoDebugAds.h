#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;

class chetoDebugAds {
public:
    chetoDebugAds(chetoDebug *debug);

    void hook() const;
    
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
}; 