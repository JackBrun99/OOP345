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


#include "logger.h"
#include <utility>

namespace seneca {

    Logger::~Logger() {
        delete[] m_events;
    }

    Logger::Logger(Logger&& other) noexcept
        : m_events(other.m_events), m_count(other.m_count)
    {
        other.m_events = nullptr;
        other.m_count  = 0;
    }

    Logger& Logger::operator=(Logger&& other) noexcept {
        if (this != &other) {
            delete[] m_events;
            m_events       = other.m_events;
            m_count        = other.m_count;
            other.m_events = nullptr;
            other.m_count  = 0;
        }
        return *this;
    }

    void Logger::addEvent(const Event& event) {
        // Allocate a new array one element larger and copy existing events over
        Event* tmp = new Event[m_count + 1];
        for (size_t i = 0; i < m_count; ++i)
            tmp[i] = m_events[i];
        tmp[m_count] = event;

        delete[] m_events;
        m_events = tmp;
        ++m_count;
    }

    std::ostream& operator<<(std::ostream& os, const Logger& logger) {
        for (size_t i = 0; i < logger.m_count; ++i)
            os << logger.m_events[i] << '\n';
        return os;
    }

} // namespace seneca
