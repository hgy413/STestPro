package com.engine.a;

import android.app.Activity;

import com.aimline.pro.client.core.AppCallback;
import com.hj.assistpro.norecord.LineFragment;

public class APCallback extends AppCallback.EmptyCallbackDelegate {
    private static final String TAG = "APCallback";

    @Override
    public void afterActivityCreate(Activity activity) {
        super.afterActivityCreate(activity);
        String actName = activity.getClass().getName();
        if (actName.contains("com.miniclip.soccerstars.SoccerStarsActivity")) {
            activity.getFragmentManager()
                    .beginTransaction().add(android.R.id.content,
                            new LineFragment(), "LineFragment").commitAllowingStateLoss();
        }
    }
}
