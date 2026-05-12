#include "round_robin.hpp"

#include <algorithm>
#include <queue>

namespace cse4733
{
    void round_robin::run(std::vector<std::shared_ptr<cse4733::IProcess>> &processes, int quantum)
    {
        int n = processes.size();
        std::queue<std::shared_ptr<cse4733::IProcess>> ready_queue;
        
        for (auto &process : processes)
        {
            ready_queue.push(process);
        }
        
        int current_time = 0;
        
        while (!ready_queue.empty())
        {
            auto process = ready_queue.front();
            ready_queue.pop();
            
            int remaining_time = process->get_remaining_time();
            int execution_time = std::min(quantum, remaining_time);
            
            current_time += execution_time;
            remaining_time -= execution_time;
            process->set_remaining_time(remaining_time);
            
            if (remaining_time > 0)
            {
                ready_queue.push(process);
            }
            else
            {
                process->set_completion_time(current_time);
                
                int arrival_time = process->get_arrival_time();
                int turnaround_time = current_time - arrival_time;
                process->set_turnaround_time(turnaround_time);
                
                int burst_time = process->get_burst_time();
                int waiting_time = turnaround_time - burst_time;
                process->set_waiting_time(waiting_time);
            }
        }
    }

    void round_robin::print_results(std::vector<std::shared_ptr<cse4733::IProcess>> &processes)
    {
        int total_waiting = 0;
        int total_turnaround = 0;
        int n = processes.size();

        std::cout << "Round Robin Scheduling:\n";
        std::cout << "Process ID\tCompletion Time\tBurst Time\tArrival Time\tWaiting Time\tTurnaround Time\n";
        
        for (const auto &item : processes)
        {
            std::cout << "  " << item->to_string() << std::endl;
            total_turnaround += item->get_turnaround_time();
            total_waiting += item->get_waiting_time();
        }
        
        std::cout << "  Average Waiting Time: " << (double)total_waiting / n << std::endl;
        std::cout << "  Average Turnaround Time: " << (double)total_turnaround / n << std::endl;
    }
}
