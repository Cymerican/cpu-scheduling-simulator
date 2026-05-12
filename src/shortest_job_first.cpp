#include "shortest_job_first.hpp"

#include <algorithm>
#include <iostream>

namespace cse4733
{
    auto shortest_job_first::operator()(const std::shared_ptr<cse4733::IProcess> &a,
                                        const std::shared_ptr<cse4733::IProcess> &b) -> bool
    {
        return a->get_burst_time() < b->get_burst_time();
    }

    void shortest_job_first::run(std::vector<std::shared_ptr<cse4733::IProcess>> &processes)
    {
        std::sort(processes.begin(), processes.end(), shortest_job_first());
        
        int current_time = 0;
        
        for (auto &process : processes)
        {
            int burst_time = process->get_burst_time();
            int completion_time = current_time + burst_time;
            process->set_completion_time(completion_time);
            
            int arrival_time = process->get_arrival_time();
            int turnaround_time = completion_time - arrival_time;
            process->set_turnaround_time(turnaround_time);
            
            int waiting_time = turnaround_time - burst_time;
            process->set_waiting_time(waiting_time);
            
            current_time += burst_time;
        }
    }

    void shortest_job_first::print_results(std::vector<std::shared_ptr<cse4733::IProcess>> &processes)
    {
        int n = processes.size();
        int total_waiting = 0;
        int total_turnaround = 0;

        std::cout << "SJF Scheduling:\n";
        std::cout << "Process ID\tCompletion Time\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time\n";

        for (const auto &item : processes)
        {
            std::cout << "  " << item->to_string() << std::endl;
            total_turnaround += item->get_turnaround_time();
            total_waiting += item->get_waiting_time();
        }

        double average_waiting_time = static_cast<double>(total_waiting) / n;
        double average_turnaround_time = static_cast<double>(total_turnaround) / n;

        std::cout << "  Average Waiting Time: " << average_waiting_time << std::endl;
        std::cout << "  Average Turnaround Time: " << average_turnaround_time << std::endl
                  << std::endl;
    }
}
