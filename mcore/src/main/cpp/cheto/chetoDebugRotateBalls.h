#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;

class chetoDebugRotateBalls {
public:
    chetoDebugRotateBalls(chetoDebug *debug);

    void hook() const;

public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
};
