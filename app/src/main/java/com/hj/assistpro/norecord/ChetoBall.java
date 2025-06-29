package com.hj.assistpro.norecord;

import android.graphics.Paint;
import android.graphics.PointF;

import com.google.gson.annotations.SerializedName;
import com.hj.assistpro.MainApp;

import java.util.Vector;

public class ChetoBall {
    ChetoBall() {
        for (int i = 0; i < 30; i++) {
            mBalls[i] = new chetoBall();
        }
        mBallCount = 0;
        initPaints();
    }

    public static class chetoPoint {
        @SerializedName("a")
        public double x;
        @SerializedName("b")
        public double y;
    };

    public static class chetoRect {
        @SerializedName("a")
        public double left;
        @SerializedName("b")
        public double top;
        @SerializedName("c")
        public double right;
        @SerializedName("d")
        public double bottom;
    }

    public static class chetoBall {
        @SerializedName("a0")
        public int mIndex;                                // 在 mPuck中的索引
        @SerializedName("a")
        public int mNumber;                                // 球的编号

        @SerializedName("f0")
        public double mRadius;                             // 球的半径

        @SerializedName("f")
        public Vector<chetoPoint> mPts = new Vector<>();   // 球在一次运行计算中，所有碰撞的坐标点

        @SerializedName("g")
        public int mTeamId;

        @SerializedName("h")
        public boolean mIsSelected;                            // 是否被选中，作为击球点
    }

    public static class chetoTable {
        @SerializedName("a0")
        public boolean mIsInGame;
        @SerializedName("a1")
        public boolean mIsTableMode;
        @SerializedName("a2")
        public int mFlipped;
        @SerializedName("a3")
        public int mTeam1;
        @SerializedName("a4")
        public int mTeam2;

        /*
1.Android坐标系：
    原点在左上角(0,0)
    x轴向右为正
    y轴向下为正
2.mAngle角度坐标系（数学坐标系）：
    以球的位置(x,y)为原点
    x轴向右为正
    y轴向上为正
    逆时针旋转角度增加
        *
        * */
        @SerializedName("a5")
        public double mAngle;    // 当前击球角度,这只是一个临时值，因为人手会抖动，所以肯定会有小变化，用于画线验证一下
    }

    @SerializedName("a")
    public chetoBall[] mBalls = new chetoBall[30];       // 30个球的数据, 球的索引就是number
    @SerializedName("b")
    int mBallCount;
    @SerializedName("d")
    public chetoTable mTableInfo = new chetoTable();       // table相关信息

    // 绘制相关
    public float[] getBallPtsByIndex(int index, PointF circlePoint) {
        if (index >= 0 && index < mBallCount
                && mBalls[index].mPts.size() >= 1) { // 有可能只添加一次，比如lucky shots的简接击球
            int count = mBalls[index].mPts.size() * 4;
            float[] pts = new float[count];
            int size = mBalls[index].mPts.size();
            for (int i = 0; i < size - 1; i++) {
                pts[4 * i] = (float) mBalls[index].mPts.get(i).x;
                pts[4 * i + 1] = (float) mBalls[index].mPts.get(i).y;
                pts[4 * i + 2] = (float) mBalls[index].mPts.get(i + 1).x;
                pts[4 * i + 3] = (float) mBalls[index].mPts.get(i + 1).y;
            }
            circlePoint.x = (float) mBalls[index].mPts.get(size-1).x;
            circlePoint.y = (float) mBalls[index].mPts.get(size-1).y;
            return pts;
        }
        return null;
    }

 public int getTeamType(int index) { //0我方球 1对手球 2小足球
     if (index >= 0 && index < mBallCount) {
         int ballTeamId = mBalls[index].mTeamId;

         // 如果是小足球
         if (ballTeamId == 0) {
             return 2; // 小足球
         }

         // 确定我方队伍ID
         int myTeamId;
         if (mTableInfo.mFlipped == 0) {
             myTeamId = mTableInfo.mTeam1; // 我方是team1
         } else {
             myTeamId = mTableInfo.mTeam2; // 我方是team2
         }

         // 判断球是我方还是对手方
         if (ballTeamId == myTeamId) {
             return 0; // 我方球
         } else {
             return 1; // 对手球
         }
     }
     return 0; // 索引无效，默认返回0
 }

    public Paint[] ballPaints = new Paint[3];
    public Paint[] ballCirclePaint = new Paint[3];
    public Paint selBallPaint = new Paint();
    private void initPaints() {
        // 我方的球
        ballPaints[0] = new Paint();
        ballPaints[0].setAntiAlias(true);
        ballPaints[0].setStyle(Paint.Style.FILL);
        ballPaints[0].setColor(0xFFFF0000);
        ballPaints[0].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);
        ballCirclePaint[0] = new Paint();
        ballCirclePaint[0].setAntiAlias(true);
        ballCirclePaint[0].setStyle(Paint.Style.FILL);
        ballCirclePaint[0].setColor(0xFFFF0000);
        ballCirclePaint[0].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);

        // 对手的球
        ballPaints[1] = new Paint();
        ballPaints[1].setAntiAlias(true);
        ballPaints[1].setStyle(Paint.Style.FILL);
        ballPaints[1].setColor(0xFFFFFF00);
        ballPaints[1].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 1.3f);
        ballCirclePaint[1] = new Paint();
        ballCirclePaint[1].setAntiAlias(true);
        ballCirclePaint[1].setStyle(Paint.Style.FILL);
        ballCirclePaint[1].setColor(0xFFFFFF00);
        ballCirclePaint[1].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 1.3f);

        // 小足球
        ballPaints[2] = new Paint();
        ballPaints[2].setAntiAlias(true);
        ballPaints[2].setStyle(Paint.Style.FILL);
        ballPaints[2].setColor(0xFF00CCFF);
        ballPaints[2].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);
        ballCirclePaint[2] = new Paint();
        ballCirclePaint[2].setAntiAlias(true);
        ballCirclePaint[2].setStyle(Paint.Style.FILL);
        ballCirclePaint[2].setColor(0xFF00CCFF);
        ballCirclePaint[2].setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);

        selBallPaint = new Paint();
        selBallPaint.setAntiAlias(true);
        selBallPaint.setStyle(Paint.Style.STROKE);
        selBallPaint.setColor(0xFFff0000);
        selBallPaint.setStrokeWidth(MainApp.getApp().getResources().getDisplayMetrics().density * 2.5f);
    }
}
