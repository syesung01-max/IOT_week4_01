// HC-SR04 초음파 센서로 거리 측정
/*
 * [회로 연결]
 * HC-SR04:
 *   - VCC → Arduino 5V
 *   - Trig → Arduino D7
 *   - Echo → Arduino D6
 *   - GND → Arduino GND
 * 
 * 주의: HC-SR04는 5V 전원 필요 (3.3V 작동 안됨)
 */
const int trigPin = 7;    // Trig 핀
const int echoPin = 6;    // Echo 핀
long duration;           // 초음파 왕복 시간
int distance;           // 계산된 거리

void setup() {
    Serial.begin(9600);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    Serial.println("HC-SR04 초음파 거리 측정");
    Serial.println("측정 범위: 2cm ~ 400cm");
    Serial.println("=======================");
}

void loop() {
    // Trig 핀 초기화
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    
    // 10μs 동안 HIGH 신호 발생 (초음파 발사)
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    // Echo 핀이 HIGH인 시간 측정 (마이크로초)
    duration = pulseIn(echoPin, HIGH);
    
    // 거리 계산 (cm)
    // 음속 340m/s = 34000cm/s = 0.034cm/μs
    // 왕복 거리이므로 2로 나눔
    distance = duration * 0.034 / 2;
    
    // 시리얼 모니터 출력
    Serial.print("측정 시간: ");
    Serial.print(duration);
    Serial.print(" μs | ");
    Serial.print("거리: ");
    
    // 유효 범위 확인
    if (distance >= 2 && distance <= 400) {
        Serial.print(distance);
        Serial.print(" cm");
        
        // 거리별 경고
        if (distance < 10) {
            Serial.print(" ⚠️ 너무 가까움!");
        } else if (distance < 30) {
            Serial.print(" ⚡ 주의");
        } else {
            Serial.print(" ✅ 안전");
        }
    } else {
        Serial.print("측정 범위 초과");
    }
    Serial.println();
    
    delay(500);  // 0.5초 대기
}
            