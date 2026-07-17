#include <LiquidCrystal_I2C.h>

// 1. ИСПРАВЛЕНО: Правильный синтаксис создания объекта
LiquidCrystal_I2C lcd(0x27, 16, 2);

const float BETA = 3950; // Коэффициент термистора

void setup() {
  Serial.begin(9600);

  lcd.init();           // Инициализация дисплея
  lcd.backlight();      // Включение подсветки

  // Приветственное сообщение
  lcd.setCursor(1, 0);  
  lcd.print("\\by I2etr0");
  
  delay(2000); // Даем 2 секунды, чтобы прочитать приветствие перед началом измерений
  lcd.clear(); // Очищаем экран для вывода температуры
}

void loop() {
  // 2. ИСПРАВЛЕНО: Оставлена только одна функция loop()
  
  int analogValue = analogRead(A0);
  
  // Защита от деления на ноль (если провод отвалится или значение будет 0)
  if (analogValue == 0) {
    analogValue = 1; 
  }

  // Формула расчета температуры (Стейнхарта-Харта в упрощенном виде)
  float celsius = 1.0 / (log(1.0 / (1023.0 / analogValue - 1.0)) / BETA + 1.0 / 298.15) - 273.15;
  
  // Вывод в Serial Monitor (для отладки)
  Serial.print("Temperature: ");
  Serial.print(celsius);
  Serial.println(" C");

  // БОНУС: Вывод температуры на экран LCD
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(celsius);
  lcd.print(" C   "); // Пробелы в конце, чтобы затереть старые длинные цифры
  
  delay(1000); // Обновляем раз в секунду
}
