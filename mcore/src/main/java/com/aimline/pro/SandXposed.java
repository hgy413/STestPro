package com.aimline.pro;

//import static com.swift.sandhook.xposedcompat.utils.DexMakerUtils.MD5;

import android.content.Context;

//import com.aimline.pro.client.core.PCore;
//import com.aimline.pro.helper.compat.BuildCompat;
//import com.swift.sandhook.HookLog;
//import com.swift.sandhook.SandHook;
//import com.swift.sandhook.SandHookConfig;
//import com.swift.sandhook.xposedcompat.XposedCompat;
//
//import java.io.File;
//import java.lang.reflect.Member;
//
//import de.robv.android.xposed.XC_MethodReplacement;
//import de.robv.android.xposed.XposedHelpers;

public class SandXposed {
    public static void init() {
//        SandHookConfig.DEBUG = false; // BuildConfig.DEBUG;
//        HookLog.DEBUG = SandHookConfig.DEBUG;
//
//        SandHookConfig.SDK_INT = Build.VERSION.SDK_INT;
//
//        SandHookConfig.compiler = SandHookConfig.SDK_INT < Build.VERSION_CODES.O;
//        SandHookConfig.delayHook = false;
//        SandHook.setHookModeCallBack(new SandHook.HookModeCallBack() {
//            @Override
//            public int hookMode(Member member) {
//                //0.auto 1.inline 2.replace
//                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
//                    return 2;  // replace
//                }
//                return 0;  // auto
//            }
//        });
//        SandHook.disableVMInline();
//        XposedCompat.cacheDir = new File(PCore.get().getContext().getCacheDir(), "sandhook_cache_general");
    }

    public static void initForXposed(Context context, String processName) {
//        XposedCompat.cacheDir = new File(context.getCacheDir(), MD5(processName));
//
//        if (BuildCompat.isS()) {
//            try {
//                XposedHelpers.findAndHookMethod(
//                        "android.content.AttributionSource",
//                        context.getClassLoader(),
//                        "checkCallingUid",
//                        new XC_MethodReplacement() {
//                            @Override
//                            protected Object replaceHookedMethod(MethodHookParam param) throws Throwable {
//                                return true;
//                            }
//                        }
//                );
//            } catch (Throwable ignore){
//            }
//        }
    }
}
