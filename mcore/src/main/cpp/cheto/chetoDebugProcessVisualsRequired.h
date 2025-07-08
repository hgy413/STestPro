#pragma once

class chetoDebug;
class chetoCalc;
class chetoGameFunc;
class chetoCalcBackUp;
class chetoDebugProcessVisualsRequired {
public:
    chetoDebugProcessVisualsRequired(chetoDebug *debug);

    void hook() const;
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    chetoGameFunc* mCGF;
    bool mIsInProcessVisualsRequired = false;    // 标志是否在process_visualsRequired执行期间
};


