package com.hj.assistpro.norecord;

import android.app.Activity;
import android.app.Fragment;
import android.content.Context;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.view.ViewTreeObserver;
import android.widget.ImageView;
import android.widget.RelativeLayout;

import com.aimline.pro.helper.utils.VLog;
import google.gson.internal.host.HostContextThemeWrapper;
import google.gson.internal.host.HostResource;

import com.engine.d.AutoPlayHelper;
import com.hj.assistpro.R;
import com.hj.assistpro.utils.CustomUtils;

public class LineFragment extends Fragment {
    private static final String TAG = "LineFragment";
    public LineView mLineView;
    public ImageView mAutoPlayView;

    private View mView;
    private int mScreenWidth;
    private int mScreenHeight;

    public Handler mHandler;

    private final ViewTreeObserver.OnGlobalLayoutListener mOnGlobalLayoutListener = new ViewTreeObserver.OnGlobalLayoutListener() {
        @Override
        public void onGlobalLayout() {
            Context context = getContext();
            if (context instanceof Activity) {
                View decorView = ((Activity) context).getWindow().getDecorView();
                if (decorView.getWidth() != mScreenWidth || decorView.getHeight() != mScreenHeight) {
                    mScreenWidth = decorView.getWidth();
                    mScreenHeight = decorView.getHeight();
                    initView();
                }
            }
        }
    };


    @Override
    public View onCreateView(LayoutInflater inflater, ViewGroup container, Bundle savedInstanceState) {
        LayoutInflater inflater2 = inflater.cloneInContext(new HostContextThemeWrapper());
        return inflater2.inflate(R.layout.guide, container, false);
    }

    @Override
    public void onViewCreated(View view, Bundle savedInstanceState) {
        super.onViewCreated(view, savedInstanceState);
        mView = view;
        mHandler = new Handler(Looper.myLooper());

        getActivityWidthAndHeight();
        refreshLine();
    }

    private void getActivityWidthAndHeight() {
        Activity activity = getActivity();
        if (activity == null) {
            return;
        }

        final View decorView = activity.getWindow().getDecorView();
        ViewTreeObserver observer = decorView.getViewTreeObserver();
        observer.addOnGlobalLayoutListener(mOnGlobalLayoutListener);
    }

    private void initView() {
        mHandler.postDelayed(new Runnable() {
            @Override
            public void run() {
                try {
                    if (mLineView == null) {
                        mLineView = new LineView(getActivity());
                        ViewGroup.LayoutParams layoutParams = new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
                        ((ViewGroup) mView).addView(mLineView, 0, layoutParams);
                    }

                    if (mAutoPlayView == null) {
                        mAutoPlayView = new ImageView(getActivity());
                        RelativeLayout.LayoutParams rlLayout = new RelativeLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
                        rlLayout.addRule(RelativeLayout.ALIGN_PARENT_TOP);
                        rlLayout.addRule(RelativeLayout.CENTER_HORIZONTAL);
                        rlLayout.topMargin = CustomUtils.dip2px(getActivity(), 20);
                        mAutoPlayView.setLayoutParams(rlLayout);
                        mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_pause));
                        mAutoPlayView.setScaleType(ImageView.ScaleType.FIT_XY);
                        ((ViewGroup) mView).addView(mAutoPlayView, 1);
                        mAutoPlayView.setAlpha(0xd0);
                        mAutoPlayView.setOnClickListener(view -> handleAutoPlay());
                    }


                } catch (Exception e) {
                    VLog.e(TAG, "Error initializing LineView", e);
                }
            }
        }, 2000L);
    }

    private void refreshLine() {
        // todo
        if (mLineView != null) {
            mLineView.invalidate();
        }

        mHandler.postDelayed(() -> refreshLine(), 20);
    }

    private void handleAutoPlay() {
        AutoPlayHelper.mIsAutoPlay = !AutoPlayHelper.mIsAutoPlay;
        reflashAutoPlayDrawable();
    }

    private void reflashAutoPlayDrawable() {
        if (AutoPlayHelper.mIsAutoPlay) {
            mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_play));
        } else {
            mAutoPlayView.setImageDrawable(HostResource.get().getDrawable(R.drawable.auto_pause));
        }
    }
}
