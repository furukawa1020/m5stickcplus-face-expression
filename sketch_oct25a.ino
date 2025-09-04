#include <M5StickCPlus.h>

#define SPEAKER_PIN 25  // M5StickC PlusのブザーPIN
#define TONE_CHANNEL 0  // PWMチャンネル

// 閾値設定
const float TAP_THRESHOLD = 1.5;   // 横方向の加速度 (X軸) 閾値
const float LIFT_THRESHOLD = 1.5;  // Z軸加速度の閾値
const float ROTATION_THRESHOLD = 120.0; // ジャイロ回転速度の閾値

struct Feature {
    int type;
    int variation;
};

struct Expression {
    Feature eyes;
    Feature mouth;
    Feature cheeks;
};

Expression currentExpression;

// 関数プロトタイプ
void changeExpression();
void displayExpression(Expression exp);
void drawEyes(int type);
void drawMouth(int type);
void drawCheeks(int type);
void showSurprisedExpression();
void showHappyExpression();
void showDizzyExpression();
void playTalkingSound();
void playSurprisedSound();
void playHappySound();
void playDizzySound();

void setup() {
    M5.begin();
    M5.Imu.Init();
    M5.Lcd.setRotation(3);
    M5.Lcd.fillScreen(BLACK);
    randomSeed(analogRead(0));

    // ブザー設定
    ledcSetup(TONE_CHANNEL, 1000, 8);
    ledcAttachPin(SPEAKER_PIN, TONE_CHANNEL);

    changeExpression();
    displayExpression(currentExpression);
}

void loop() {
    M5.update();

    float accelX, accelY, accelZ;
    float gyroX, gyroY, gyroZ;

    // IMUデータ取得
    M5.Imu.getAccelData(&accelX, &accelY, &accelZ);
    M5.Imu.getGyroData(&gyroX, &gyroY, &gyroZ);

    // **タップ（驚いた表情）**
    if (abs(accelX) > TAP_THRESHOLD) {
        showSurprisedExpression();
        playSurprisedSound();
        delay(500);
        displayExpression(currentExpression);
    }

    // **持ち上げ（嬉しい表情）**
    if (accelZ > LIFT_THRESHOLD) {
        showHappyExpression();
        playHappySound();
        delay(500);
        displayExpression(currentExpression);
    }

    // **回転（めまいの表情）**
    if (abs(gyroX) > ROTATION_THRESHOLD || abs(gyroY) > ROTATION_THRESHOLD) {
        showDizzyExpression();
        playDizzySound();
        delay(500);
        displayExpression(currentExpression);
    }
}

// **表情変更**
void changeExpression() {
    currentExpression.eyes.type = random(3);  // 目の種類: 通常(0), 驚き(1), 無(2)
    currentExpression.mouth.type = random(3); // 口の種類: 直線(0), 笑顔(1), 驚き(2)
    currentExpression.cheeks.type = random(2); // 頬の種類: なし(0), 赤い(1)
}

// **表情表示**
void displayExpression(Expression exp) {
    M5.Lcd.fillScreen(BLACK);
    drawEyes(exp.eyes.type);
    drawMouth(exp.mouth.type);
    drawCheeks(exp.cheeks.type);
}

// **驚いた表情**
void showSurprisedExpression() {
    M5.Lcd.fillScreen(BLACK);
    drawEyes(1);
    drawMouth(2);
    drawCheeks(0);
}

// **嬉しい表情**
void showHappyExpression() {
    M5.Lcd.fillScreen(BLACK);
    drawEyes(0);
    drawMouth(1);
    drawCheeks(1);
}

// **めまいの表情**
void showDizzyExpression() {
    M5.Lcd.fillScreen(BLACK);
    drawEyes(2);
    drawMouth(0);
    drawCheeks(0);
}

// **しゃべってる風の音**
void playTalkingSound() {
    for (int i = 0; i < 5; i++) {
        int freq = random(300, 800);
        ledcWriteTone(TONE_CHANNEL, freq);
        delay(random(50, 150));
        ledcWriteTone(TONE_CHANNEL, 0);
        delay(random(50, 100));
    }
}

// **驚いた音**
void playSurprisedSound() {
    ledcWriteTone(TONE_CHANNEL, 1000);
    delay(100);
    ledcWriteTone(TONE_CHANNEL, 1200);
    delay(100);
    ledcWriteTone(TONE_CHANNEL, 0);
}

// **嬉しい音**
void playHappySound() {
    for (int freq = 600; freq <= 1200; freq += 100) {
        ledcWriteTone(TONE_CHANNEL, freq);
        delay(50);
    }
    ledcWriteTone(TONE_CHANNEL, 0);
}

// **めまいの音**
void playDizzySound() {
    for (int i = 0; i < 5; i++) {
        int freq = (i % 2 == 0) ? 500 : 300;
        ledcWriteTone(TONE_CHANNEL, freq);
        delay(100);
    }
    ledcWriteTone(TONE_CHANNEL, 0);
}

// **目の描画**
void drawEyes(int type) {
    int leftEyeX = 50;   // 左目のX座標を左へ
    int rightEyeX = 140; // 右目のX座標を右へ
    int eyeY = 40;       // 目のY座標をさらに上へ（間隔広げる）

    switch (type) {
        case 0: // 通常の目（点）
            M5.Lcd.fillCircle(leftEyeX, eyeY, 2, WHITE); // 小さい点
            M5.Lcd.fillCircle(rightEyeX, eyeY, 2, WHITE);
            break;
        case 1: // 驚いた目（大きな円）
            M5.Lcd.drawCircle(leftEyeX, eyeY, 8, WHITE);
            M5.Lcd.drawCircle(rightEyeX, eyeY, 8, WHITE);
            break;
        case 2: // めまい（×の目）
            M5.Lcd.drawLine(leftEyeX - 5, eyeY - 5, leftEyeX + 5, eyeY + 5, WHITE);
            M5.Lcd.drawLine(leftEyeX - 5, eyeY + 5, leftEyeX + 5, eyeY - 5, WHITE);
            M5.Lcd.drawLine(rightEyeX - 5, eyeY - 5, rightEyeX + 5, eyeY + 5, WHITE);
            M5.Lcd.drawLine(rightEyeX - 5, eyeY + 5, rightEyeX + 5, eyeY - 5, WHITE);
            break;
    }
}

// **口の描画**
void drawMouth(int type) {
    int mouthX = 80;
    int mouthY = 100; // 口をさらに下へ（間隔広げる）

    switch (type) {
        case 0: // 直線の口
            M5.Lcd.drawLine(mouthX, mouthY, mouthX + 40, mouthY, WHITE);
            break;
        case 1: // 笑顔
            M5.Lcd.drawLine(mouthX + 10, mouthY + 5, mouthX + 30, mouthY + 5, WHITE);
            break;
        case 2: // 驚いた口（円）
            M5.Lcd.fillCircle(mouthX + 20, mouthY + 5, 10, WHITE);
            break;
    }
}

// **頬の描画**
void drawCheeks(int type) {
    if (type == 1) {
        M5.Lcd.fillCircle(60, 75, 5, RED);  // ほっぺたを上へ
        M5.Lcd.fillCircle(130, 75, 5, RED);
    }
}






