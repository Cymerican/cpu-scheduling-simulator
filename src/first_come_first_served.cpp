#include "first_come_first_served.hpp"

#include <iostream>

namespace cse4733
{

    void first_come_first_served::run(std::vector<std::shared_ptr<cse4733::IProcess>> &processes)
    {
        int current_time = 0;
        
        // For all processes
        for (auto &process : processes)
        {
            // Get the burst time
            int burst_time = process->get_burst_time();
            
            // Set the completion time to the current time plus the burst time
            int completion_time = current_time + burst_time;
            process->set_completion_time(completion_time);
            
            // Set the turnaround time to the completion time minus the arrival time
            int arrival_time = process->get_arrival_time();
            int turnaround_time = completion_time - arrival_time;
            process->set_turnaround_time(turnaround_time);
            
            // Set the waiting time to the turnaround time minus the burst time
            int waiting_time = turnaround_time - burst_time;
            process->set_waiting_time(waiting_time);
            
            // Add burst time to current time
            current_time += burst_time;
        }
    }

    void first_come_first_served::print_results(std::vector<std::shared_ptr<cse4733::IProcess>> &processes)
    {
        std::cout << "FCFS Scheduling:" << std::endl
                  << "  Process ID\tCompletion Time\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time" << std::endl;

        int total_waiting = 0;
        int total_turnaround = 0;
        for (const auto &item : processes)
        {
            std::cout << "  " << item->to_string() << std::endl;
            total_waiting += item->get_waiting_time();
            total_turnaround += item->get_turnaround_time();
        }
        std::cout << "  Average waiting time (tics): " << static_cast<float>(total_waiting) / processes.size() << std::endl;
        std::cout << "  Average turnaround time (tics): " << static_cast<float>(total_turnaround) / processes.size() << std::endl
                  << std::endl;
    }

}
