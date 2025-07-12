#include "chetoNativeBall.h"
#include "core/log.h"

chetoPoint::chetoPoint() {
    reset();
}

chetoPoint::chetoPoint(double x, double y) {
    this->x = x;
    this->y = y;
}

void chetoPoint::setPoint(double x, double y) {
    this->x = x;
    this->y = y;
}

void chetoPoint::reset() {
    x = y = 0.0;
}

cJSON* chetoPoint::toJson() {
    cJSON* obj = cJSON_CreateObject();
    cJSON* item_x = cJSON_CreateNumber(x);
    cJSON* item_y = cJSON_CreateNumber(y);
    cJSON_AddItemToObject(obj, "a", item_x);
    cJSON_AddItemToObject(obj, "b", item_y);
    return obj;
}

chetoRect::chetoRect() {
    reset();
}

void chetoRect::setRect(double l, double t, double r, double b) {
    left = l; top = t; right = r; bottom = b;
}

void chetoRect::reset() {
    left = top = right = bottom = 0.0;
}

cJSON* chetoRect::toJson() {
    cJSON* obj = cJSON_CreateObject();
    cJSON* item_left = cJSON_CreateNumber(left);
    cJSON* item_top = cJSON_CreateNumber(top);
    cJSON* item_right = cJSON_CreateNumber(right);
    cJSON* item_bottom = cJSON_CreateNumber(bottom);
    cJSON_AddItemToObject(obj, "a", item_left);
    cJSON_AddItemToObject(obj, "b", item_top);
    cJSON_AddItemToObject(obj, "c", item_right);
    cJSON_AddItemToObject(obj, "d", item_bottom);
    return obj;
}

chetoBall::chetoBall() {
    reset();
}

chetoBall::~chetoBall() {
    reset();
}

void chetoBall::reset() {
    mIndex = mNumber = -1; // 这里和8 ball不同，改为-1
    mRadius = 0.0;
    for (int i = 0; i < mPts.size(); ++i) {
        delete mPts[i];
    }
    mPts.clear();
    mTeamType = -1;
    mIsSelected = false;
}

cJSON* chetoBall::toJson() {
    cJSON* obj = cJSON_CreateObject();
    cJSON* item_index = cJSON_CreateNumber(mIndex);
    cJSON* item_number = cJSON_CreateNumber(mNumber);

    cJSON_AddItemToObject(obj, "a0", item_index);
    cJSON_AddItemToObject(obj, "a", item_number);

    cJSON* item_radius = cJSON_CreateNumber(mRadius);
    cJSON_AddItemToObject(obj, "f0", item_radius);
    cJSON* array_pts = cJSON_CreateArray();
    for (int i = 0; i < mPts.size(); ++i) {
        cJSON_AddItemToArray(array_pts, mPts[i]->toJson());
    }
    cJSON_AddItemToObject(obj, "f", array_pts);

    cJSON* item_teamtype = cJSON_CreateNumber(mTeamType);
    cJSON_AddItemToObject(obj, "g", item_teamtype);

    cJSON* item_isselected = cJSON_CreateBool(mIsSelected);
    cJSON_AddItemToObject(obj, "h", item_isselected);
    return obj;
}

chetoTable::chetoTable() {
    reset();
}

void chetoTable::reset() {
    mIsInGame = false;
    mIsTableMode = false; // 是否是平板模式
    mFlipped = false; // 对手先出手，mFlipped 为 1，我方先出手为0
    mAngle = 0.0; // 当前击球角度
    
    // 清理 mTableShape
    for (int i = 0; i < mTableShape.size(); ++i) {
        delete mTableShape[i];
    }
    mTableShape.clear();
}

cJSON* chetoTable::toJson() {
    cJSON *obj = cJSON_CreateObject();
    cJSON* item_isInGame = cJSON_CreateBool(mIsInGame);
    cJSON* item_isTableMode = cJSON_CreateBool(mIsTableMode);
    cJSON* item_flipped = cJSON_CreateBool(mFlipped);
    cJSON* item_angle = cJSON_CreateNumber(mAngle);
    cJSON_AddItemToObject(obj, "a0", item_isInGame);
    cJSON_AddItemToObject(obj, "a1", item_isTableMode);
    cJSON_AddItemToObject(obj, "a2", item_flipped);
    cJSON_AddItemToObject(obj, "a5", item_angle);
    
    // 添加 mTableShape 序列化
    cJSON* array_tableShape = cJSON_CreateArray();
    for (int i = 0; i < mTableShape.size(); ++i) {
        cJSON_AddItemToArray(array_tableShape, mTableShape[i]->toJson());
    }
    cJSON_AddItemToObject(obj, "a6", array_tableShape);
    
    return obj;
}

chetoNativeBall::chetoNativeBall() {
    reset();
}

void chetoNativeBall::reset() {
    for (int i = 0; i < 30; ++i) {
        mBalls[i].reset();
    }
    mBallCount = 0;
    mTableInfo.reset();
}

void chetoNativeBall::addPosition(int index, int number, double radius, int teamType, bool isSelected,  double x, double y) {
    if (number >= 0 && number < 30 && index >= 0 && index < 30) { // 这里只能用30限制，因为可能mPuckCount还没初始化
        if (x != 0.0 || y != 0.0) { // 增加一层过滤
            mBalls[index].mIndex = index;
            mBalls[index].mNumber = number;
            mBalls[index].mRadius = radius;
            mBalls[index].mPts.push_back(new chetoPoint(x, y));
            mBalls[index].mTeamType = teamType; // 球的队伍类型
            mBalls[index].mIsSelected = isSelected; // 是否被选中，作为击球点
            //RLOGE("chetoNativeBall::addPosition: size:%d index:%d, number:%d, x:%f, y:%f", mBalls[index].mPts.size(), index, number, x, y);
        }
    }
}

char* chetoNativeBall::toJson() {
    cJSON* obj = cJSON_CreateObject();
    cJSON* array_pucks = cJSON_CreateArray();
    for (int i = 0; i < 30; ++i) {
        cJSON_AddItemToArray(array_pucks, mBalls[i].toJson());
    }
    cJSON* item_ballCount = cJSON_CreateNumber(mBallCount);

    cJSON_AddItemToObject(obj, "a", array_pucks);
    cJSON_AddItemToObject(obj, "b", item_ballCount);
    cJSON_AddItemToObject(obj, "d", mTableInfo.toJson());

    char* out = cJSON_Print(obj);
    cJSON_Delete(obj);
    return out;
}