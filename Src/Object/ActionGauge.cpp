#include <DxLib.h>
#include <algorithm>
#include <cmath>
#include "../Common/Color.h"
#include "ActionGauge.h"

ActionGauge::ActionGauge()
    : barPosition_(0.0f)
    , barSpeed_(1.0f)
    , isVisible_(false)
    , isMoving_(false)
    , greenStart_(0.0f), greenEnd_(0.0f)
    , yellowStart_(0.0f), yellowEnd_(0.0f)
    , redStart_(0.0f), redEnd_(0.0f)
{
}

void ActionGauge::Start(float greenW, float yellowW, float redW, float speed)
{
    constexpr float MARGIN = 0.05f;             //各ゾーン間の余白比率
    constexpr float INITIAL_MISS_WIDTH = 0.03f; //最初のミスゾーン比率

    enum class ZoneType { GREEN, YELLOW, RED };
    struct ZoneInfo {
        ZoneType type;
        float width;
    };

    ZoneInfo zones[3] = {
        { ZoneType::GREEN,  greenW },
        { ZoneType::YELLOW, yellowW },
        { ZoneType::RED,    redW }
    };

    //ゾーンの並び順をランダムにシャッフル
    for (int i = 2; i > 0; --i) {
        int j = GetRand(i);
        std::swap(zones[i], zones[j]);
    }

    //シャッフルされた順に左から座標を割り振る
    float currentPos = INITIAL_MISS_WIDTH;
    for (const auto& zone : zones) {
        float start = currentPos;
        float end = start + zone.width;

        switch (zone.type) {
        case ZoneType::GREEN:
            greenStart_ = start;
            greenEnd_ = end;
            break;
        case ZoneType::YELLOW:
            yellowStart_ = start;
            yellowEnd_ = end;
            break;
        case ZoneType::RED:
            redStart_ = start;
            redEnd_ = end;
            break;
        }

        currentPos = end + MARGIN;
    }

    barPosition_ = 0.0f;
    barSpeed_ = speed + (GetRand(70) / 100.0f); //基準速度 + ランダム幅(0.00～0.70)
    isVisible_ = true;
    isMoving_ = true;
}

void ActionGauge::Update(float deltaTime)
{
    if (!isMoving_) return;

    barPosition_ += barSpeed_ * deltaTime;

    //右端で折り返し
    if (barPosition_ >= 1.0f) {
        barPosition_ = 1.0f;
        barSpeed_ = -std::fabs(barSpeed_);
    }
    //左端まで戻ったら時間切れ (MISS)
    else if (barSpeed_ < 0.0f && barPosition_ <= 0.0f) {
        barPosition_ = 0.0f;
        isMoving_ = false;
    }
}

void ActionGauge::Draw()
{
    //土台枠（常に描画）
    const unsigned int colorBg = GetColor(0, 0, 0);
    const unsigned int colorBorder = GetColor(255, 255, 255);

    DrawBox(GAUGE_X, GAUGE_Y, GAUGE_X + GAUGE_WIDTH, GAUGE_Y + GAUGE_HEIGHT, colorBg, TRUE);
    DrawBox(GAUGE_X, GAUGE_Y, GAUGE_X + GAUGE_WIDTH, GAUGE_Y + GAUGE_HEIGHT, colorBorder, FALSE);
    DrawBox(GAUGE_X + 1, GAUGE_Y + 1, GAUGE_X + GAUGE_WIDTH - 1, GAUGE_Y + GAUGE_HEIGHT - 1, colorBorder, FALSE);

    if (!isVisible_) return;

    //判定ゾーン描画
    auto drawZone = [&](float startRatio, float endRatio, unsigned int color) {
        int left = GAUGE_X + static_cast<int>(startRatio * GAUGE_WIDTH);
        int right = GAUGE_X + static_cast<int>(endRatio * GAUGE_WIDTH);
        DrawBox(left, GAUGE_Y + 2, right, GAUGE_Y + GAUGE_HEIGHT - 2, color, TRUE);
        };

    drawZone(greenStart_, greenEnd_, GetColor(80, 200, 80));    //GOOD
    drawZone(yellowStart_, yellowEnd_, GetColor(255, 220, 0));  //GREAT
    drawZone(redStart_, redEnd_, GetColor(255, 60, 60));        //PERFECT

    //バー（ポインタ）描画
    int currentX = GAUGE_X + static_cast<int>(barPosition_ * GAUGE_WIDTH);
    DrawLine(currentX, GAUGE_Y - 4, currentX, GAUGE_Y + GAUGE_HEIGHT + 4, colorBorder, 6);
}

GaugeState ActionGauge::PressButton()
{
    if (!isVisible_) return GaugeState::MISS;

    isMoving_ = false;

    if (barPosition_ >= redStart_ && barPosition_ <= redEnd_)    return GaugeState::PERFECT;
    if (barPosition_ >= yellowStart_ && barPosition_ <= yellowEnd_) return GaugeState::GREAT;
    if (barPosition_ >= greenStart_ && barPosition_ <= greenEnd_)  return GaugeState::GOOD;

    return GaugeState::MISS;
}

float ActionGauge::GetResultRate(GaugeState state)
{
    switch (state) {
    case GaugeState::PERFECT: return 1.0f;
    case GaugeState::GREAT:   return 0.5f;
    case GaugeState::GOOD:    return 0.1f;
    case GaugeState::MISS:
    default:                  return 0.0f;
    }
}

void ActionGauge::Reset()
{
    barPosition_ = 0.0f;
    barSpeed_ = 1.0f;
    isVisible_ = false;
    isMoving_ = false;
}