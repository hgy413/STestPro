#pragma once

class chetoDebug;
class chetoCalc;
class chetoDebugProcessVisualsRequired {
public:
    chetoDebugProcessVisualsRequired(chetoDebug *debug);

    void hook();
public:
    chetoDebug *mDebug;
    chetoCalc* mCALC;
    bool mIsInProcessVisualsRequired = false;    // 标志是否在process_visualsRequired执行期间
};


