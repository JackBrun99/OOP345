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


#ifndef SENECA_TIMEMONITOR_H
#define SENECA_TIMEMONITOR_H

#include "event.h"
#include <chrono>
#include <string>

namespace seneca {

    class TimeMonitor {
        std::string m_name{};
        std::chrono::steady_clock::time_point m_start{};
    public:
        void  startEvent(const char* name);
        Event stopEvent();
    };

} // namespace seneca

#endif // SENECA_TIMEMONITOR_H
