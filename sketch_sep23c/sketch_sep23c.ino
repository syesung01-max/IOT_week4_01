// 조도센서와 LED 핀 설정
const int ldrPin = A0;
const int ledPin = 9;

// 변수 설정
int ldrValue = 0;
int brightness = 0;
float voltage = 0.0; // 전압 값 저장을 위해 float 타입 사용

void setup() {
  // 시리얼 통신 시작 (결과 확인용)
  Serial.begin(9600);
  // LED 핀을 출력 모드로 설정
  pinMode(ledPin, OUTPUT);

  Serial.println("======================================");
  Serial.println("  조도센서 실험: 전압, 조도값, LED 밝기 ");
  Serial.println("======================================");
}

void loop() {
  // 1. 조도센서 값 읽기 (0-1023)
  ldrValue = analogRead(ldrPin);

  // 2. 아날로그 값을 전압으로 변환
  // 5V가 1023에 해당하므로, 5.0 / 1023.0으로 변환 비율 계산
  voltage = ldrValue * (5.0 / 1023.0);
  
  // 3. 조도값에 따라 LED 밝기 반전
  brightness = map(ldrValue, 0, 1023, 255, 0);

  // 4. LED 밝기 적용
  analogWrite(ledPin, brightness);

  // 5. 시리얼 모니터에 값 출력
  Serial.print("전압: ");
  Serial.print(voltage);
  Serial.print("V | 조도값: ");
  Serial.print(ldrValue);
  Serial.print(" | LED 밝기: ");
  Serial.println(brightness);

  // 0.1초 대기
  delay(100);
}