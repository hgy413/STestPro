package com.hj.assistpro.activity;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.util.Log;
import android.view.View;
import android.widget.Button;
import android.widget.ImageView;

import com.engine.b.APManager;
import com.hj.assistpro.BuildConfig;
import com.hj.assistpro.R;
import com.hj.assistpro.utils.FBUtils;
import com.hj.assistpro.utils.GPUtils;

public class MainActivity extends AppCompatActivity implements View.OnClickListener {

    private static final String TAG = "MainActivity";

    private ImageView mIvTBChecker;
    private ImageView mIvGstoreLogin;
    private Button mStartGameBtn;
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        Log.e(TAG, "MCoreTest onCreate");
        // 提前安装GP和FB
        GPUtils.initGPlay();
        FBUtils.initFBook();
        initView();
    }

    private void initView() {
        mIvTBChecker = findViewById(R.id.ivTBChecker);
        mIvGstoreLogin = findViewById(R.id.ivGstoreLogin);
        mStartGameBtn = findViewById(R.id.start_game_btn);

        mIvTBChecker.setOnClickListener(this);
        mIvGstoreLogin.setOnClickListener(this);
        mStartGameBtn.setOnClickListener(this);
    }

    @Override
    public void onClick(View view) {
        switch (view.getId()) {
            case R.id.ivTBChecker:{
                APManager.getInstance().startApk("gr.nikolasspyr.integritycheck");
            }
            break;
            case R.id.ivGstoreLogin:{
                APManager.getInstance().startApk("com.android.vending");
            }
            break;
            case R.id.start_game_btn: {
                startGame();
            }
            break;
        }
    }

    public void startGame() {
        APManager.getInstance().startGameInVbox(this);
    }
}