package com.aimline.pro.client.hook;

import android.accounts.Account;
import android.content.ComponentName;
import android.content.Intent;
import android.text.TextUtils;
import android.util.Log;

import com.aimline.pro.base.MethodProxy;
import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.ArrayUtils;
import com.aimline.pro.helper.utils.VLog;

import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.HashMap;

public class StartActivityProxy extends MethodProxy {
    private static final String TAG = "SATPXY";
    @Override
    public String getMethodName() {
        return "startActivity";
    }

    @Override
    public Object call(Object who, Method method, Object... args) throws Throwable {
        int intentIndex = ArrayUtils.indexOfObject(args, Intent.class, 1);
        if (intentIndex < 0) {
            return super.call(who, method, args);
        }

        Intent intent = new Intent((Intent) args[intentIndex]);
        VLog.e(TAG, "intent org= ", intent);
        if (intent.getData() != null) {
            // 去掉 cmp=com.android.chrome/org.chromium.chrome.browser.customtabs.CustomTabActivity
            if (intent.getData().toString().startsWith("https://m.facebook.com/")) {
                Intent webIntent = new Intent(Intent.ACTION_VIEW, intent.getData());
                webIntent.setPackage(intent.getPackage());
                if (PCore.get().isWXMoon()) {
                    // 在waxmoon中，小米手机，会默认跳到小米浏览器, 另外waxmoon检测不到"com.android.chrome"
                    webIntent.setPackage("com.android.chrome");
                }
                args[intentIndex] = webIntent;
                VLog.e(TAG, "intent package = ", intent.getPackage());
                VLog.e(TAG, "intent modify = ", webIntent);
            }
            VLog.e(TAG, "intent org data = ", intent.getData().toString());
        }
        // intent.getData() = http://play.google.com/store/license/paywall?id=com.miniclip.carrom
        // level:debug tag:ActivityTaskManager 监听
        // START u0 {act=APAP-com.android.vending-com.google.android.finsky.activities.MainActivity-0 flg=0x18080000 cmp=com.excelliance.multiaccounts/com.excelliance.kxqp.platform.proxy.gameplugin.ActivityProxy$P04 (has extras)} with LAUNCH_MULTIPLE from uid 11525 (BAL_ALLOW_VISIBLE_WINDOW) result code=0
        if (intent.getData() != null
                && intent.getData().toString().contains("com.miniclip.soccerstars")
                && TextUtils.equals(intent.getPackage(), "com.android.vending")) {
            // 这里本来是 APAP-com.android.vending-com.google.android.finsky.activities.MainActivity-0
            // 但尝试双开打开google store，如果是首次打开没有登陆，它是 { act=android.intent.action.MAIN cmp=com.android.vending/com.google.android.finsky.unauthenticated.activity.UnauthenticatedMainActivity (has extras) }
            // 所以设置为android.intent.action.MAIN
            intent.setAction("android.intent.action.MAIN");
            intent.setData(null);
            intent.setPackage("com.android.vending");
            intent.setComponent(new ComponentName("com.android.vending", "com.google.android.finsky.activities.MainActivity"));
            args[intentIndex] = intent;
            VLog.e(TAG, "intent modify= ", intent);
        }

        // carrom的google登陆，先直接跳到google store登陆，然后再点一次就成功了
        if (intent.getAction() != null
                && intent.getAction().contains("com.google.android.gms.auth.GOOGLE_SIGN_IN")) {
            HashMap<String, ArrayList<Account>> accountList = PCore.get().getAccountsByConfig(0, "com.google", "*ALL*");
            if (accountList == null || accountList.isEmpty()) {
                if (PCore.get().isAppInstalled("com.android.vending")) {
                    intent.setAction("android.intent.action.MAIN");
                    intent.setData(null);
                    intent.setPackage("com.android.vending");
                    intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);
                    intent.setComponent(new ComponentName("com.android.vending", "com.google.android.finsky.activities.MainActivity"));
                    args[intentIndex] = intent;
                    VLog.e(TAG, "intent modify= ", intent);
                }
            }
        }

        return super.call(who, method, args);
    }
}
