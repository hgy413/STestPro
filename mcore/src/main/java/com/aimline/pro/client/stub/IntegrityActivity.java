package com.aimline.pro.client.stub;

import android.app.Activity;
import android.os.Bundle;

import com.aimline.pro.helper.utils.VLog;

public class IntegrityActivity extends Activity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        VLog.e("LicenseClientV3", "IntegrityActivity");
    }
}
