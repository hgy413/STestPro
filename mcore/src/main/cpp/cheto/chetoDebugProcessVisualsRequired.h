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
};


