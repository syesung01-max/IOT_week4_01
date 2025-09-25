// NTC 온도센서 읽기
/*
 * [회로 연결]
 * NTC 서미스터(10kΩ):
 *   - 한쪽 다리 → 5V
 *   - 다른쪽 다리 → 10kΩ 저항 → GND
 *   - 중간점(NTC와 저항 사이) → Arduino A1
 * 
 * 참고: NTC는 극성이 없으므로 방향 상관없음
 */
const int ntcPin = A1;        // NTC 연결 핀
const float BETA = 3950;      // NTC 베타 계수
const float R0 = 10000;       // 25°C에서의 저항값 (10kΩ)
const float T0 = 298.15;      // 25°C를 켈빈으로 (273.15 + 25)
const float Rfixed = 10000;   // 고정 저항 10kΩ

void setup() {
    Serial.begin(9600);
    Serial.println("NTC 온도 센서 모니터링");
    Serial.println("=====================");
}

void loop() {
    // ADC 값 읽기 (0-1023)
    int adcValue = analogRead(ntcPin);
    
    // 전압 계산 (0-5V)
    float voltage = adcValue * (5.0 / 1023.0);
    
    // NTC 저항 계산 (분압 회로)
    float Rntc = Rfixed * (5.0 / voltage - 1.0);
    
    // 온도 계산 (켈빈)
    float T = 1.0 / (1.0/T0 + (1.0/BETA) * log(Rntc/R0));
    
    // 섭씨로 변환
    float tempC = T - 273.15;
    
    // 시리얼 모니터 출력
    Serial.print("ADC값: ");
    Serial.print(adcValue);
    Serial.print(" | 전압: ");
    Serial.print(voltage, 2);
    Serial.print("V | 저항: ");
    Serial.print(Rntc, 0);
    Serial.print("Ω | 온도: ");
    Serial.print(tempC, 1);
    Serial.println("°C");
    
    // 온도에 따른 경고
    if (tempC > 30) {
        Serial.println("⚠️ 고온 경고!");
    } else if (tempC < 10) {
        Serial.println("⚠️ 저온 경고!");
    }
    
    delay(1000);  // 1초 대기
}