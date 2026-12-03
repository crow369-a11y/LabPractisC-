#include "header.h"

#include <iomanip>

Time::Time() : hours_(0), minutes_(0) {}

Time::Time(int hours, int minutes) {
  if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
    hours_ = 0;
    minutes_ = 0;
  } else {
    hours_ = static_cast<short int>(hours);
    minutes_ = static_cast<short int>(minutes);
  }
}

int Time::hours() const {
  return hours_;
}

int Time::minutes() const {
  return minutes_;
}

bool Time::set_hours(short int new_hours) {
  if (new_hours < 0 || new_hours > 23) {
    return false;
  }
  hours_ = new_hours;
  return true;
}

bool Time::set_minutes(short int new_minutes) {
  if (new_minutes < 0 || new_minutes > 59) {
    return false;
  }
  minutes_ = new_minutes;
  return true;
}

bool Time::set_time(short int new_hours, short int new_minutes) {
  if (new_hours < 0 || new_hours > 23 || new_minutes < 0 || new_minutes > 59) {
    return false;
  }
  hours_ = new_hours;
  minutes_ = new_minutes;
  return true;
}

std::ostream &operator<<(std::ostream &out, const Time &time) {
  out << std::setw(2) << std::setfill('0') << time.hours() << ":"
      << std::setw(2) << std::setfill('0') << time.minutes();
  return out;
}

Time Time::SubtractTime(const Time &other) const {
  int current_minutes = hours_ * 60 + minutes_;
  int other_minutes = other.hours_ * 60 + other.minutes_;
  int result_minutes = current_minutes - other_minutes;
  
  if (result_minutes < 0) {
    result_minutes += 1440;
  }
  
  return Time(result_minutes / 60, result_minutes % 60);
}

Time &Time::operator--() {
  if (hours_ == 0 && minutes_ == 0) {
    hours_ = 23;
    minutes_ = 59;
  } else if (minutes_ == 0) {
    hours_--;
    minutes_ = 59;
  } else {
    minutes_--;
  }
  return *this;
}

Time Time::operator--(int) {
  Time old_time = *this;
  --(*this);
  return old_time;
}

Time::operator short int() const {
  return hours_;
}

Time::operator bool() const {
  return (hours_ != 0 || minutes_ != 0);
}

Time Time::operator+(unsigned int minutes) const {
  int total_mins = hours_ * 60 + minutes_ + minutes;
  total_mins %= 1440;
  return Time(total_mins / 60, total_mins % 60);
}

Time Time::operator+(const Time &other) const {
  int total_mins = hours_ * 60 + minutes_ + other.hours_ * 60 + other.minutes_;
  total_mins %= 1440;
  return Time(total_mins / 60, total_mins % 60);
}