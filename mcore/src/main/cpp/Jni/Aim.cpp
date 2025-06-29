#include "Aim.h"
#include "chetoCalc.h"

jint jni_setChetoData(JNIEnv *env, jclass instance, jobject context, jstring strJson, jstring strNativeData) {
    return 0;
}

jstring jni_getChetoData(JNIEnv *env, jclass instance, jdouble screenWidth, jdouble screenheight) {
    char *hello = "";

    if (cheto == nullptr) {
        RLOGE("new chetoCalc screenWidth: %f, screenheight: %f", screenWidth, screenheight);
        cheto = new chetoCalc(screenWidth, screenheight);
    }
    if (cheto != nullptr) {
        cheto->setScreenInfo(screenWidth, screenheight); // 发现传入的宽度会变
        cheto->mScreenBD->mTableInfo.mIsInGame = cheto->mGP->mIsInGame;
        cheto->mScreenBD->mTableInfo.mIsTableMode = cheto->mGP->mIsTableMode;
        cheto->mScreenBD->mTableInfo.mAngle = cheto->mCGF->getControlsAngle(); // 实时更新角度
        hello = cheto->mScreenBD->toJson();
        jstring ret = env->NewStringUTF(hello);
        free(hello);
        return ret;
    }

    return env->NewStringUTF(hello);
}

jint AimInit(JNIEnv* env, void* reserved) {
    ALOGE("AimInit start");
    JNINativeMethod getMethods[] = {{AY_OBFUSCATE("setUnuseData"),AY_OBFUSCATE("(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;)I"),(void*)(jni_setChetoData)},
                                    {AY_OBFUSCATE("getUnuseData"),AY_OBFUSCATE("(DD)Ljava/lang/String;"),(void*)(jni_getChetoData)}};
    jclass nativeEngineClass1 = (jclass) env->NewGlobalRef(env->FindClass(AY_OBFUSCATE("com/aimline/pro/norecord/BallDataNative")));
    if (env->RegisterNatives(nativeEngineClass1, getMethods, sizeof(getMethods) / sizeof(getMethods[0])) < 0) {
        return JNI_ERR;
    }

    return JNI_VERSION_1_6;
}
