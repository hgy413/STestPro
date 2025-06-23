#include "chetoGameFunc.h"

chetoGameFunc::chetoGameFunc(chetoCalc* calc) : chetoGameFixFunc(calc) {
    mCGD = new chetoGameData();
}

chetoGameFunc::~chetoGameFunc() {
    delete mCGD;
}

u_long chetoGameFunc::gameManager() {
    if (!mCGD->mIsInit) {
        return 0;
    }

    if (mCGD->gameManager_add_off) {
        safe_read(u_long, gameManager_v, mCGD->sobase, mCGD->gameManager_add_off)
        return gameManager_v;
    }

    return 0;
}

u_long chetoGameFunc::table() {
    u_long GameManager_v = gameManager();
    if (isValidPtr(GameManager_v)) {
        safe_read(u_long, table_v, GameManager_v, mCGD->table_off)
        return table_v;
    }
    return 0;
}

u_long chetoGameFunc::getGlobalClass(char* clzName) {
    u_long (*GetGlobalClass_func)(char*);
    *(u_long *) (&GetGlobalClass_func) = (u_long) (mCGD->sobase + mCGD->getGlobalClass_fun_off);
    return GetGlobalClass_func(clzName);
}

/*
u_long fun_addr = mCGF->getClassFunc(ball, mCGF->mCGD->sobase + 0x2F90FD8);
LOGE("getClassFunc-fun_offset:%p[%s]", fun_addr - mCGF->mCGD->sobase, (char *) (*(u_long *) (mCGF->mCGD->sobase + 0x2F90FD8)));
 LOGE("getClassFunc-fun_offset:%p[%s]", fun_addr - mCGF->mCGD->sobase, (char **) (cheto->mCGF->mCGD->sobase + 0x2F90FD8));
 * */
u_long chetoGameFunc::getClassFunc(u_long a1, u_long funNameOffset) {
    if (a1 != 0) { // 防止某些时候对象没有初始化
        u_long (*getClassFunc_func)(u_long a1, char** a2);// 实际是char**
        *(u_long *) (&getClassFunc_func) = (u_long) (mCGD->sobase + mCGD->getClassFunc_fun_off);
        return getClassFunc_func(a1, reinterpret_cast<char **>(funNameOffset));
    }
    return 0;
}


u_long chetoGameFunc::countByEnumeratingWithState(u_long a1, u_long* result) {
    safe_read(u_long, count, a1, sizeof(u_long));
    if (result[0] < count) {
        result[0] = count;
        safe_readex(u_long, result[1], a1, 3 * sizeof(u_long));
        //result[1] = *(u_long *) (a1 + 3 * sizeof(u_long)); // indexOfObject的首地址
        result[2] = a1;
        return count;
    }
    return 0;
}

// 坐标系
void chetoGameFunc::nodeToParentTransform(Gl_type *Transform_out, u_long node_v) {
    Gl_type *_Transform = 0;
    if (!isValidPtr(node_v)) {
        return;
    }
    if (*(unsigned char *) (node_v + mCGD->_isTransformDirty_off)) {
        //
    } else {
        _Transform = (Gl_type *) (node_v + mCGD->_transform_off);
        if (isValidPtr((u_long) _Transform)) {
            Transform_out[0] = _Transform[0];
            Transform_out[1] = _Transform[1];
            Transform_out[2] = _Transform[2];
            Transform_out[3] = _Transform[3];
            Transform_out[4] = _Transform[4];
            Transform_out[5] = _Transform[5];
        }
    }
}


// 自实现
double chetoGameFunc::cc_time(u_long collision) {
    if (isValidPtr(collision)) {
        double time_v = 0;
        safe_readex(double, time_v, collision, 0x8);
        return time_v;
    }
    return 0;
}

u_long chetoGameFunc::cc_objectAtIndex(u_long a1, int index) {
    if (isValidPtr(a1)) {
        safe_read(u_long, count, a1, sizeof(u_long));
        if (count > index) {// count
            // return *(u_long *)(*(u_long *)(a1 + 3 * sizeof(u_long)) + 4 * index);
            safe_read(u_long, base_addr, a1, 3 * sizeof(u_long));
            safe_read(u_long, result, base_addr, 4 * index);
            return result;
        }
    }
    return 0;
}

bool chetoGameFunc::cc_isMoving(u_long ball) {
    if (isValidPtr(ball)) {
        safe_read(double, velocityX, ball, mCGD->Ball_velocity_off);
        safe_read(double, velocityY, ball, mCGD->Ball_velocity_off + 8);

        bool isMovingInX = (velocityX != 0.0);
        bool isMovingInY = (velocityY != 0.0);

        return isMovingInX || isMovingInY;
    }
    return false;
}

bool chetoGameFunc::cc_isMovingOrSpinning(u_long ball) {
    if (!isValidPtr(ball)) {
        return false;
    }

    safe_read(double, velocityX, ball, mCGD->Ball_velocity_off);      // 0x18
    safe_read(double, velocityY, ball, mCGD->Ball_velocity_off + 8);  // 0x20

    safe_read(double, spinX, ball, mCGD->Ball_spin_off);        // 0x28
    safe_read(double, spinY, ball, mCGD->Ball_spin_off + 8);    // 0x30
    safe_read(double, spinZ, ball, mCGD->Ball_spin_off + 16);   // 0x38

    // 如果球的速度和前两个自旋方向都为0
    if (velocityX == 0.0 &&
        velocityY == 0.0 &&
        spinX == 0.0 &&
        spinY == 0.0 &&
        spinZ == 0.0) {
        return false;
    }

    // 任一速度或前两个自旋分量不为0，即认为球在运动
    return true;
}