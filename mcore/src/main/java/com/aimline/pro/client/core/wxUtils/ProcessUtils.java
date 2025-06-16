package com.aimline.pro.client.core.wxUtils;

import android.app.ActivityManager;
import android.content.Context;
import android.os.Process;
import android.text.TextUtils;

import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.InputStreamReader;

public class ProcessUtils {
    private static String sCurProcessName;
    private static ProcessType sProcessType = ProcessType.TYPE_UNKNOWN;

    public enum ProcessType {
        TYPE_UNKNOWN,
        TYPE_CLIENT,
        TYPE_APP,
        TYPE_ASSIST,
        TYPE_SERVICE
    }

    public static ProcessType tryGetProcessType(Context context) {
        if (sProcessType == ProcessType.TYPE_UNKNOWN) {
            String packageName = context.getPackageName();
            String curProcessName = getCurProcessName(context);
            if (TextUtils.equals(curProcessName, packageName) || TextUtils.equals(curProcessName, packageName + ":client")) {
                sProcessType = ProcessType.TYPE_CLIENT;
            } else if (TextUtils.equals(curProcessName, packageName + ":core")) {
                sProcessType = ProcessType.TYPE_SERVICE;
            } else if (TextUtils.equals(curProcessName, packageName + ":assist")) {
                sProcessType = ProcessType.TYPE_ASSIST;
            } else {
                sProcessType = ProcessType.TYPE_APP;
            }
        }
        return sProcessType;
    }

    public static boolean isService() {
        return sProcessType == ProcessType.TYPE_SERVICE;
    }

    public static boolean isClient() {
        return sProcessType == ProcessType.TYPE_CLIENT;
    }

    public static boolean isAssist() {
        return sProcessType == ProcessType.TYPE_ASSIST;
    }

    public static boolean isApp() {
        return sProcessType == ProcessType.TYPE_APP;
    }

    public static String getCurProcessName(Context context) {
        String processName = sCurProcessName;
        if (TextUtils.isEmpty(processName)) {
            try {
                int myPid = Process.myPid();
                for (ActivityManager.RunningAppProcessInfo runningAppProcessInfo : ((ActivityManager) context.getSystemService(Context.ACTIVITY_SERVICE)).getRunningAppProcesses()) {
                    if (runningAppProcessInfo.pid == myPid) {
                        String processInfoName = runningAppProcessInfo.processName;
                        sCurProcessName = processInfoName;
                        return processInfoName;
                    }
                }
            } catch (Exception unused) {
            }
            String procProcessName = getProcessNameFromProc(-1);
            sCurProcessName = procProcessName;
            return procProcessName;
        }
        return processName;
    }

    public static String getProcessNameFromProc(int pid) {
        BufferedReader bufferedReader;
        if (pid == -1) {
            pid = Process.myPid();
        }
        try {
            bufferedReader = new BufferedReader(new InputStreamReader(new FileInputStream("/proc/" + pid + "/cmdline"), "iso-8859-1"));
        } catch (Throwable ignored) {
            bufferedReader = null;
        }
        try {
            StringBuilder stringBuilder = new StringBuilder();
            while (true) {
                int readChar = bufferedReader.read();
                if (readChar <= 0) {
                    break;
                }
                stringBuilder.append((char) readChar);
            }
            String processName = stringBuilder.toString();
            try {
                bufferedReader.close();
            } catch (Exception ignored) {
            }
            return processName;
        } catch (Throwable ignored) {
            if (bufferedReader != null) {
                try {
                    bufferedReader.close();
                } catch (Exception ignored2) {
                }
            }
            return null;
        }
    }
}
