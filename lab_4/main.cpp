#include "header.h"

#include <iostream>
#include <limits>

int main() {
  Time t1;
  int hours = 0;
  int minutes = 0;

  while (true) {
    std::cout << "Enter hours (0-23): ";
    if (std::cin >> hours && hours >= 0 && hours <= 23) {
      break;
    }
    std::cout << "Incorrect hours. Try again." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  while (true) {
    std::cout << "Enter minutes (0-59): ";
    if (std::cin >> minutes && minutes >= 0 && minutes <= 59) {
      break;
    }
    std::cout << "Incorrect minutes. Try again." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  Time t2(hours, minutes);
  Time t3 = t2;

  std::cout << "Default: " << t1 << std::endl;
  std::cout << "With parameters: " << t2 << std::endl;
  std::cout << "Copy: " << t3 << std::endl;

  int hours2 = 0;
  int minutes2 = 0;

  while (true) {
    std::cout << "Enter second hours (0-23): ";
    if (std::cin >> hours2 && hours2 >= 0 && hours2 <= 23) {
      break;
    }
    std::cout << "Incorrect second hours. Try again." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  while (true) {
    std::cout << "Enter second minutes (0-59): ";
    if (std::cin >> minutes2 && minutes2 >= 0 && minutes2 <= 59) {
      break;
    }
    std::cout << "Incorrect second minutes. Try again." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  Time second_time(hours2, minutes2);
  Time subtract_result = t2.SubtractTime(second_time);

  std::cout << "First time: " << t2 << std::endl;
  std::cout << "Second time: " << second_time << std::endl;
  std::cout << "Subtract result: " << subtract_result << std::endl;
  std::cout << "t2 hours: " << t2.hours() << std::endl;
  std::cout << "t2 minutes: " << t2.minutes() << std::endl;

  int new_hours = 0;
  while (true) {
    std::cout << "Enter new hours to test set_hours: ";
    if (std::cin >> new_hours) {
      break;
    }
    std::cout << "Input error. Enter a number." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  bool hours_ok = t2.set_hours(static_cast<short int>(new_hours));
  std::cout << "set_hours returned: " << std::boolalpha << hours_ok
            << std::endl;
  std::cout << "t2 after set_hours: " << t2 << std::endl;

  int new_minutes = 0;
  while (true) {
    std::cout << "Enter new minutes to test set_minutes: ";
    if (std::cin >> new_minutes) {
      break;
    }
    std::cout << "Input error. Enter a number." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  bool minutes_ok = t2.set_minutes(static_cast<short int>(new_minutes));
  std::cout << "set_minutes returned: " << minutes_ok << std::endl;
  std::cout << "t2 after set_minutes: " << t2 << std::endl;

  int new_time_hours = 0;
  int new_time_minutes = 0;

  while (true) {
    std::cout << "Enter new hours to test set_time: ";
    if (std::cin >> new_time_hours) {
      break;
    }
    std::cout << "Input error. Enter a number." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  while (true) {
    std::cout << "Enter new minutes to test set_time: ";
    if (std::cin >> new_time_minutes) {
      break;
    }
    std::cout << "Input error. Enter a number." << std::endl;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  bool time_ok = t2.set_time(static_cast<short int>(new_time_hours),
                             static_cast<short int>(new_time_minutes));
  std::cout << "set_time returned: " << time_ok << std::endl;
  std::cout << "t2 after set_time: " << t2 << std::endl;

  std::cout << "\n--- Testing decrement operators ---\n";
  Time pre_test(10, 0);
  std::cout << "Before --pre_test: " << pre_test << std::endl;
  --pre_test;
  std::cout << "After --pre_test: " << pre_test << std::endl;

  Time post_test(10, 0);
  std::cout << "\nBefore post_test--: " << post_test << std::endl;
  Time old_value = post_test--;
  std::cout << "Returned value (old): " << old_value << std::endl;
  std::cout << "Current value (new): " << post_test << std::endl;

  Time midnight_test(0, 0);
  std::cout << "\nBefore decrementing 00:00: " << midnight_test << std::endl;
  --midnight_test;
  std::cout << "After decrementing 00:00: " << midnight_test << std::endl;

  std::cout << "\n--- Testing cast to short int ---\n";
  Time cast_test(14, 45);
  std::cout << "Time: " << cast_test << std::endl;
  short int only_hours = static_cast<short int>(cast_test);
  std::cout << "Extracted hours (static_cast<short int>): " << only_hours
            << std::endl;

  std::cout << "\n--- Testing cast to bool ---\n";
  Time zero_time(0, 0);
  Time non_zero_time(0, 1);

  if (zero_time) {
    std::cout << "00:00 is evaluated as true (WRONG!)\n";
  } else {
    std::cout << "00:00 is evaluated as false (CORRECT!)\n";
  }

  if (non_zero_time) {
    std::cout << "00:01 is evaluated as true (CORRECT!)\n";
  } else {
    std::cout << "00:01 is evaluated as false (WRONG!)\n";
  }

  std::cout << "\n--- Testing binary + operators ---\n";
  Time t_plus1(23, 50);
  std::cout << "23:50 + 20 mins = " << (t_plus1 + 20u) << std::endl;

  Time t_plus2(22, 40);
  Time t_plus3(3, 35);
  std::cout << "22:40 + 03:35 = " << (t_plus2 + t_plus3) << std::endl;

  return 0;
}