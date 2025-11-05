#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

int c = 0, s = 0;
double v;
int g;
void setup()
{
    // Initialize the IO and ISR
    // enable software serial
    Serial.begin(9600);

    pinMode(2, OUTPUT); // led
    digitalWrite(2, LOW);
    pinMode(3, OUTPUT); // buzzer
    digitalWrite(3, LOW);
    analogReference(DEFAULT);
    lcd.begin(16, 2);
}
void loop()
{

    v = mapf(analogRead(A0), 0, 1023, 0, 7);
    if (v < 2.5 && s == 1)
    {
        s = 0;
    }
    if (v > 2.5 && s == 0)
    {
        s = 1;
        c++;
    }

    lcd.setCursor(0, 0);
    lcd.print("C:");
    lcd.print(c);
    lcd.print("   ");

    Serial.print(c);
    Serial.print(" ");
    Serial.println(v);
    lcd.setCursor(0, 1);
    lcd.print("Vol. Gen.: ");
    lcd.print(v);
    lcd.print("    ");

    delay(200);
}
double mapf(double val, double in_min, double in_max, double out_min, double out_max)
{
    return (val - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}