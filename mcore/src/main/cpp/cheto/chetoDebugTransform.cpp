#include "chetoDebugTransform.h"
#include "chetoCalc.h"
#include "chetoDebug.h"
#include "chetoGameFunc.h"
#include "mystack.h"

HOOK_DEF(void, nodeToParentTransform, Gl_type *Transform_out, u_long node_v, char** a3) {
    if (*(unsigned char *) (node_v + cheto->mCGF->mCGD->CCNode__isTransformDirty_off)) {
        orig_nodeToParentTransform(Transform_out, node_v, a3);
    } else {
        cheto->mCGF->nodeToParentTransform(Transform_out, node_v);
    }
}

HOOK_DEF(void, nodeToWorldTransform, Gl_type *Transform, u_long PlaygroundNode, char** a3) {
    cheto->mCGF->nodeToWorldTransform(Transform, PlaygroundNode);
    u_long table_v = cheto->mCGF->table();
    safe_read(u_long, mPlaygroundNode, table_v, cheto->mCGF->mCGD->Table_mPlaygroundNode_off);
    if (mPlaygroundNode == PlaygroundNode) {
//        callstackLogcat(ANDROID_LOG_WARN, "nodeToWorldTransform");
//        RLOGE("nodeToWorldTransform1:PlaygroundNode:0x%08lx[0x%08lx], Transform:[%f--%f--%f--%f--%f--%f]",
//              PlaygroundNode, mPlaygroundNode, Transform[0], Transform[1], Transform[2], Transform[3], Transform[4], Transform[5]);
    }
}

HOOK_DEF(void, convertToWorldSpace, Gl_type *World_positon, u_long PlaygroundNode, char** a3, Gl_type Table_X, Gl_type Table_Y) {
    cheto->mCGF->convertToWorldSpace(World_positon, PlaygroundNode, Table_X, Table_Y);
    u_long table_v = cheto->mCGF->table();
    safe_read(u_long, mPlaygroundNode, table_v, cheto->mCGF->mCGD->Table_mPlaygroundNode_off);
//    if (mPlaygroundNode == PlaygroundNode) {
//        RLOGE("convertToWorldSpace:PlaygroundNode:0x%08lx[0x%08lx], World_positon:[%f--%f], Table_X:%f, Table_Y:%f",
//              PlaygroundNode, mPlaygroundNode, World_positon[0], World_positon[1], Table_X, Table_Y);
//    }
}

HOOK_DEF(void, ballPositionInPoints, Gl_type *World_positon, char** a2, u_long table_v, char** a3, u_long ball) {
    cheto->mCGF->cc_ballPositionInPoints(World_positon, table_v, ball);
}

chetoDebugTransform::chetoDebugTransform(chetoDebug *debug) {
    mDebug = debug;
    mCALC = debug->mCALC;
    mCGF = mCALC->mCGF;
}

u_long nodeToParentTransform_off = 0;
u_long nodeToWorldTransform_off = 0;
u_long convertToWorldSpace_off = 0;
u_long ballPositionInPoints_off = 0;
void chetoDebugTransform::hook() const {
    if (strstr(mCALC->mCGF->mCGD->soname.c_str(), "-949.so")) {
        //36.3.4
        //nodeToParentTransform_off = 0x12984e0;
        // 如果要测试坐标系，就得把 chetoGameFunc::nodeToParentTransform中注释函数打开
//        nodeToWorldTransform_off = 0x12988f4;
//        convertToWorldSpace_off = 0x1298c50;
        ballPositionInPoints_off = 0xf35820;
    }

    // hook
    u_long sobase = mCALC->mCGF->mCGD->sobase;
    if (nodeToParentTransform_off) {
        shadowhook_hook_func_addr((void *) (sobase + nodeToParentTransform_off),
                                  (void *) new_nodeToParentTransform,
                                  (void **) &orig_nodeToParentTransform);
    }

    if (nodeToWorldTransform_off) {
        shadowhook_hook_func_addr((void *) (sobase + nodeToWorldTransform_off),
                                  (void *) new_nodeToWorldTransform,
                                  (void **) &orig_nodeToWorldTransform);
    }

    if (convertToWorldSpace_off) {
        shadowhook_hook_func_addr((void *) (sobase + convertToWorldSpace_off),
                                  (void *) new_convertToWorldSpace,
                                  (void **) &orig_convertToWorldSpace);
    }

    if (ballPositionInPoints_off) {
        shadowhook_hook_func_addr((void *) (sobase + ballPositionInPoints_off),
                                  (void *) new_ballPositionInPoints,
                                  (void **) &orig_ballPositionInPoints);
    }
} 