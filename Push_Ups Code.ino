#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#define clearbit(x, y) (x &= ~y)
#define setbit(x, y) (x |= y)
#define bitn(p) (0x01 << (p))
#define checkbit(x, y) ((x) & (y))

int a = 1;
int count = 0;
int right_hip, count_angle, right_foot, count_angle1, left_hip, count_angle2, left_foot, count_angle3, left_hand, count_angle4, right_hand, count_angle5;

int main() {
  DDRD = 0xFC;
  DDRB = 0xFF;
  TCNT1 = 0x00;
  OCR1A = 21;
  TCCR1A = 0x00;
  TCCR1B = 0x0A;
  TIMSK1 = 0x02;
  SREG = 0x80;
  home_position();
  convert();
  PORTB = 0b11111111;
  PORTC = 0b00000000;
  while (1) {
    if (a == 1) {
      _delay_ms(500);
      for (int c = 1; c <= 35; c++) {
        right_hand--;
        left_hand++;
        convert();
      }
      _delay_ms(10);
      for (int c = 1; c <= 90; c++) {
        right_hip--;
        left_hip++;
        convert();
      }
      _delay_ms(10);
      for (int c = 1; c <= 70; c++) {
        right_foot--;
        left_foot++;
        convert();
      }
      _delay_ms(10);
      a = 2;
    }
    for (int c = 1; c <= 30; c++) {
      right_hand--;
      left_hand++;
      right_foot--;
      left_foot++;
      convert_slow();
    }
    _delay_ms(10);
    for (int c = 1; c <= 30; c++) {
      right_hand++;
      left_hand--;
      right_foot++;
      left_foot--;
      convert_slow();
    }
    _delay_ms(10);
  }
  PORTC = 0b00000001;
  PORTB = 0b11111111;
  _delay_ms(500);
  PORTC = 0b00000010;
  _delay_ms(500);
  PORTC = 0b00000100;
  _delay_ms(500);
  PORTC = 0b00001000;
  _delay_ms(500);
  PORTC = 0b00010000;
  _delay_ms(500);
}
void convert_slow() {
  count_angle = right_hip + 46;
  count_angle1 = right_foot + 46;
  count_angle2 = left_hip + 46;
  count_angle3 = left_foot + 46;
  count_angle4 = left_hand + 46;
  count_angle5 = right_hand + 46;
  _delay_us(3500);
}
void convert() {
  count_angle = right_hip + 46;
  count_angle1 = right_foot + 46;
  count_angle2 = left_hip + 46;
  count_angle3 = left_foot + 46;
  count_angle4 = left_hand + 46;
  count_angle5 = right_hand + 46;
  _delay_us(1500);
}

void home_position() {
  right_hip = 90;
  right_foot = 90;
  left_hip = 90;
  left_foot = 90;
  left_hand = 139;
  right_hand = 41;
}

ISR(TIMER1_COMPA_vect) {
  count++;
  if (count <= count_angle) {
    setbit(PORTD, bitn(4));
  } else if ((count > count_angle) && (count < 1818)) {
    clearbit(PORTD, bitn(4));
  } else if (count >= 1818) {
    count = 0;
  }
  if (count <= count_angle1) {
    setbit(PORTD, bitn(5));
  } else if ((count > count_angle1) && (count < 1818)) {
    clearbit(PORTD, bitn(5));
  }
  if (count <= count_angle2) {
    setbit(PORTD, bitn(6));
  } else if ((count > count_angle2) && (count < 1818)) {
    clearbit(PORTD, bitn(6));
  }
  if (count <= count_angle3) {
    setbit(PORTD, bitn(7));
  } else if ((count > count_angle3) && (count < 1818)) {
    clearbit(PORTD, bitn(7));
  }
  if (count <= count_angle4) {
    setbit(PORTD, bitn(3));
  } else if ((count > count_angle4) && (count < 1818)) {
    clearbit(PORTD, bitn(3));
  }
  if (count <= count_angle5) {
    setbit(PORTD, bitn(2));
  } else if ((count > count_angle5) && (count < 1818)) {
    clearbit(PORTD, bitn(2));
  }
}
