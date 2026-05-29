/*
* Name: Jacques Lebrun Fleuristin
* Email: fjacques-lebrun@myseneca.ca
* Student Id: 102974243
* Date: 05-27-2026
* Citation:
* I declare that this submission is the result of my own work and I only copied the code that my professor
provided to complete my assignments. This submitted piece of work has not been shared with any other student
or 3rd party content provider.
*/


#include "event.h"
#include "settings.h"
#include <iomanip>

namespace seneca {

    Event::Event(const char* name, const std::chrono::nanoseconds& duration)
        : m_name(name), m_duration(duration) {}

    std::ostream& operator<<(std::ostream& os, const Event& e) {
        static int counter = 0;
        ++counter;

        // Determine field width and value based on time units
        long long value = 0;
        int fieldWidth = 11;
        std::string units = g_settings.m_time_units;

        if (units == "seconds") {
            value = std::chrono::duration_cast<std::chrono::seconds>(e.m_duration).count();
            fieldWidth = 2;
        } else if (units == "milliseconds") {
            value = std::chrono::duration_cast<std::chrono::milliseconds>(e.m_duration).count();
            fieldWidth = 5;
        } else if (units == "microseconds") {
            value = std::chrono::duration_cast<std::chrono::microseconds>(e.m_duration).count();
            fieldWidth = 8;
        } else { // nanoseconds (default)
            value = e.m_duration.count();
            fieldWidth = 11;
        }

        os << std::setw(2)  << std::right << counter
           << ": " << std::setw(40) << std::right << e.m_name
           << " -> " << std::setw(fieldWidth) << std::right << value
           << " " << units;

        return os;
    }

} // namespace seneca
