// 조도센서로 자동 LED 제어
/*
 * [회로 연결]
 * LDR (조도센서):
 *   - 한쪽 다리 → 5V
 *   - 다른쪽 다리 → 10kΩ 저항 → GND
 *   - 중간점(LDR과 저항 사이) → Arduino A0
 * LED:
 *   - 긴다리(+) → 220Ω 저항 → Arduino D9 (PWM)
 *   - 짧은다리(-) → GND
 */
const int ldrPin = A0;       // LDR 연결 핀
const int ledPin = 9;        // LED 연결 핀 (PWM)
int ldrValue = 0;            // LDR 읽은 값
int brightness = 0;          // LED 밝기

void setup() {
    Serial.begin(9600);
    pinMode(ledPin, OUTPUT);
    Serial.println("조도센서 자동 조명 시스템");
}

void loop() {
    // 조도센서 값 읽기 (0-1023)
    ldrValue = analogRead(ldrPin);
    
    // 시리얼 모니터에 출력
    Serial.print("조도값: ");
    Serial.print(ldrValue);
    
    // 어두우면 LED 켜기 (반비례)
    // map(값, 입력최소, 입력최대, 출력최소, 출력최대)
    brightness = map(ldrValue, 0, 1023, 255, 0);
    analogWrite(ledPin, brightness);
    
    Serial.print(" | LED 밝기: ");
    Serial.println(brightness);
    
    delay(100);  // 0.1초 대기
}