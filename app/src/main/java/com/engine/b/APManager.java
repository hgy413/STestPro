package com.engine.b;

import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.os.AsyncTask;
import android.os.ConditionVariable;
import android.text.TextUtils;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.client.env.VirtualRuntime;
import com.aimline.pro.helper.compat.NativeLibraryHelperCompat;
import com.aimline.pro.helper.utils.VLog;
import com.hj.assistpro.MainApp;
import com.hj.assistpro.R;
import com.hj.assistpro.activity.MainActivity;
import com.hj.assistpro.utils.Contants;
import com.hj.assistpro.utils.CustomUtils;
import com.kongzue.dialogx.dialogs.MessageDialog;
import com.kongzue.dialogx.dialogs.TipDialog;
import com.kongzue.dialogx.dialogs.WaitDialog;

import java.io.File;
import java.util.HashSet;
import java.util.Set;

public class APManager {
    private static final String TAG = "APManager";
    private static volatile APManager instance;

    public static APManager getInstance() {
        if (instance == null) {
            synchronized (APManager.class) {
                if (instance == null) {
                    instance = new APManager();
                }
            }
        }
        return instance;
    }

    public boolean startApk(String packageName) {
        if (installApk(packageName)) {
            WaitDialog.show("Waiting start");
            deleteSoFiles(MainApp.getApp());
            AsyncTask.THREAD_POOL_EXECUTOR.execute(() -> { // 异步启动游戏
                PCore.get().launchApp(0, 0, packageName, (pkgName, userId, result, strError) -> {
                    if (result != 0) {
                        MainApp.getApp().post(() -> {
                            try {
                                TipDialog.show("result:" + result + "\r\n" + strError);
                            } catch (Throwable e) {
                                //
                            }
                        });
                    } else {
                        WaitDialog.dismiss();
                    }
                });
            });
        }
        return false;
    }

    private boolean installApk(String packageName) {
        if (PCore.get().isAppInstalled(packageName)) {
            return true;
        }

        // 安装apk
        WaitDialog.show(MainApp.getApp().getString(R.string.waiting_va_environment));
        ConditionVariable condition = new ConditionVariable();
        new Thread(() -> {
            PCore.get().installPackage(0,  packageName, -2147418110);
            if (PCore.get().isMA()) { // 拷贝安装，mundo要等4秒以上
                try {
                    Thread.sleep(4000L);
                } catch (InterruptedException e) {
                    //
                }
            }
            //MLog.e(TAG, "condition.open");
            condition.open();
        }).start();
        condition.block(5000);
        WaitDialog.dismiss();
        return PCore.get().isAppInstalled(packageName);
    }

    public boolean startGameInVbox(MainActivity activity) {
        if (installGameInVbox(activity)) {
            WaitDialog.show("Waiting start game");
            deleteSoFiles(MainApp.getApp());
            AsyncTask.THREAD_POOL_EXECUTOR.execute(() -> { // 异步启动游戏
                PCore.get().launchApp(0, 0, Contants.GAME_PKGNAME, (pkgName, userId, result, strError) -> {
                    if (result != 0) {
                        MainApp.getApp().post(() -> TipDialog.show("result:" + result + "\r\n" + strError));
                    } else {
                        WaitDialog.dismiss();
                    }
                });
            });
        }

        return true;
    }

    // 删除指定目录下的所有 .so 文件
    public void deleteSoFiles(Context context) {
        // 获取应用程序的 data/data/包名/gameplugins 目录
        File pluginDir = new File(context.getApplicationInfo().dataDir, "gameplugins");
        if (pluginDir.exists() && pluginDir.isDirectory()) {
            deleteSoFilesRecursively(pluginDir);
        } else {
            VLog.e("MyTest", "Directory does not exist: " + pluginDir.getAbsolutePath());
        }
    }

    // 递归删除 .so 文件
    private static void deleteSoFilesRecursively(File dir) {
        if (dir != null && dir.isDirectory()) {
            File[] files = dir.listFiles();
            if (files != null) {
                for (File file : files) {
                    if (file.isFile() && file.getName().endsWith(".so")) {
                        if (file.delete()) {
                            VLog.e("MyTest","Deleted file: " + file.getAbsolutePath());
                        } else {
                            VLog.e("MyTest","Failed to delete file: " + file.getAbsolutePath());
                        }
                    } else if (file.isDirectory()) {
                        deleteSoFilesRecursively(file); // 递归删除子目录中的 .so 文件
                    }
                }
            }
        }
    }
    private boolean installGameInVbox(MainActivity activity) {
        Context context = MainApp.getApp();
        // 改为提前判断32-64，因为有可能这样，用户先装了64位mcore，并运行了游戏，再安装32位覆盖
        PackageInfo packageInfo = CustomUtils.findAppInstalled(context, Contants.GAME_PKGNAME);
        ApplicationInfo ai = packageInfo.applicationInfo;
        String path = ai.publicSourceDir != null ? ai.publicSourceDir : ai.sourceDir;
        if (path == null) {
            return false;
        }
        Result result = getSupportAbi(Contants.GAME_PKGNAME, path);
        boolean isCanRun = isCanRunOnCurrentProcess(result.flag);
        if (!isCanRun) {
            if (false == result.support64bit && false == result.support32bit) {
                MessageDialog.show("Carrom Parse error.",
                        "Carrom did not find any ABI. If you are on the MIUI system, please turn off MIUI optimization and reinstall Carrom.", "Ok");
                return false;
            } else {
                MessageDialog.show("Carrom Parse error.",
                        "ABI not match", "Ok");
            }
            return false;
        }

        if (PCore.get().isAppInstalled(Contants.GAME_PKGNAME)) {
            return true;
        }

        // 安装游戏
        WaitDialog.show(context.getString(R.string.waiting_va_environment));
        ConditionVariable condition = new ConditionVariable();
        new Thread(() -> {
            PCore.get().installPackage(0,  Contants.GAME_PKGNAME, -2147418110);
            //MLog.e(TAG, "condition.open");
            condition.open();
        }).start();
        condition.block(5000);
        WaitDialog.dismiss();
        return PCore.get().isAppInstalled(Contants.GAME_PKGNAME);
    }

    public static class Result {
        public boolean support64bit = false;
        public boolean support32bit = false;
        public int flag;
    }

    public static boolean isCanRunOnCurrentProcess(int flag) {
        boolean isRuntime64 = VirtualRuntime.is64bit();
        switch (flag) {
            case FLAG_RUN_32BIT:
                return !isRuntime64;
            case FLAG_RUN_64BIT:
                return isRuntime64;
            case FLAG_RUN_BOTH_32BIT_64BIT:
                return true;
            default:
                return false;
        }
    }

    public static final int FLAG_RUN_32BIT = 0;
    public static final int FLAG_RUN_BOTH_32BIT_64BIT = 1;
    public static final int FLAG_RUN_64BIT = 2;

    public static Result getSupportAbi(String packageName, String apkPath) {
        String appLibPath = null;
        try {
            appLibPath = PCore.get().getUnHookPackageManager_old().getApplicationInfo(packageName, 0).nativeLibraryDir;
        } catch (PackageManager.NameNotFoundException e) {
            //
        }
        Result result = new Result();
        File appSourceDir = new File(apkPath).getParentFile();
        File[] libFiles = appSourceDir.listFiles((dir, name) -> name.endsWith("apk"));
        Set<String> abiList = new HashSet<>();
        if (libFiles != null) {
            for (File file : libFiles) {
                Set<String> abi = NativeLibraryHelperCompat.getPackageAbiList(file.getAbsolutePath());
                if (abi.size() > 0) {
                    abiList.addAll(abi);
                }
            }
        }
        if (abiList.isEmpty()) {
            result.support64bit = true;
            result.support32bit = true;
        } else {
            if (NativeLibraryHelperCompat.contain64bitAbi(abiList)) {
                result.support64bit = true;
            }
            if (NativeLibraryHelperCompat.contain32bitAbi(abiList)) {
                result.support32bit = true;
            }
        }
        if (!abiList.isEmpty()) {
            if (result.support32bit) {
                if (result.support64bit) {
                    result.flag = FLAG_RUN_BOTH_32BIT_64BIT;
                } else {
                    result.flag = FLAG_RUN_32BIT;
                }
            } else {
                result.flag = FLAG_RUN_64BIT;
            }
        } else {
            result.flag = FLAG_RUN_32BIT;
            if (!TextUtils.isEmpty(appLibPath)) {
                if (appLibPath.contains("arm64")) {
                    result.flag = FLAG_RUN_64BIT;
                }
            }
        }
        return result;
    }
}
