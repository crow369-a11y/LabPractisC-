#ifndef HEADER_H
#define HEADER_H

#include <iostream>

class Time {
 public:
  Time();
  explicit Time(int hours, int minutes);
  Time(const Time &other) = default;

  int hours() const;
  int minutes() const;

  bool set_hours(short int new_hours);
  bool set_minutes(short int new_minutes);
  bool set_time(short int new_hours, short int new_minutes);

  Time SubtractTime(const Time &other) const;

  Time &operator--();
  Time operator--(int);

  explicit operator short int() const;
  operator bool() const;

  Time operator+(unsigned int minutes) const;
  Time operator+(const Time &other) const;

  friend std::ostream &operator<<(std::ostream &out, const Time &time);

 private:
  short int hours_;
  short int minutes_;
};

#endif