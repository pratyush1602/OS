#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <queue>
#include <chrono>
using namespace std;
struct process
{
    queue<int> cpu_burst;
    queue<int> IO_burst;
    int arrival_time;
    int p_n;
    int cpu_n = 1;
    int start = 0;
    int initial_start = -1;
    int wait=0;
};

struct CompareWait
{
    bool operator()(const pair<process *, int> &p1, const pair<process *, int> &p2)
    {
        return p1.second > p2.second;
    }
};
struct CompareProcess
{
    bool operator()(const process *p1, const process *p2)
    {
        // Higher priority comes first (max-heap)
        return p1->cpu_burst.front() > p2->cpu_burst.front();
    }
};
int main(int argc, char *argv[])
{
    std::ifstream file(argv[2]);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open the file!" << std::endl;
        return 1;
    }
    string algorithm = argv[1];
    std::string line;
    int line_count = 0;

    while (std::getline(file, line))
    {
        if (line.find('<') != std::string::npos && line.find('>') != std::string::npos)
        {
            continue;
        }
        line_count++;
    }
    file.clear();
    file.seekg(0);
    vector<process *> process_arr;
    int j = 0;
    while (std::getline(file, line))
    {
        if (line.find('<') != std::string::npos && line.find('>') != std::string::npos)
        {
            continue;
        }
        std::istringstream iss(line);
        std::vector<std::string> tokens;
        std::string token;

        while (iss >> token)
        {
            tokens.push_back(token);
        }

        process *p = new process();
        p->arrival_time = stoi(tokens[0]);

        for (size_t i = 1; i < tokens.size() - 1; ++i)
        {
            int value = stoi(tokens[i]);
            if (i % 2 == 1)
            {
                p->cpu_burst.push(value);
            }
            else
            {
                p->IO_burst.push(value);
            }
        }
        p->p_n = j + 1;
        j++;
        process_arr.push_back(p);
    }
    file.close();
    int max_com = 0;
    int sum_com = 0;
    int max_wait=0;
    int sum_wait=0;
    auto start = std::chrono::high_resolution_clock::now();
    if (algorithm == "fifo")
    {   
        cout<<"Running FIFO for "<<argv[2]<<endl;
        queue<struct process *> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;

        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty())
        {
            while (current < process_arr.size() && time == process_arr[current]->arrival_time)
            {   process_arr[current]->start=time;
                ready_q.push(process_arr[current]);
                current++;
            }
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start=time;
                ready_q.push(c.first);
            }
            if (ready_q.empty())
            {
                time++;
                continue;
            }

            process *a = ready_q.front();
            ready_q.pop();
            int n = a->cpu_burst.front();
            a->cpu_burst.pop();
            a->wait+=time-a->start;
            a->start = time;
            if (a->cpu_n == 1)
            {
                a->initial_start = time;
            }
            while (n > 0)
            {
                time++;
                n--;
                while (current < process_arr.size() && time == process_arr[current]->arrival_time)
                {
                    process_arr[current]->start=time;
                    ready_q.push(process_arr[current]);
                    current++;
                }
                while (!wait_q.empty() && time == wait_q.top().second)
                {
                    pair<process *, int> c = wait_q.top();
                    c.first->start=time;
                    wait_q.pop();
                    ready_q.push(c.first);
                }
            }
            cout << "P" << a->p_n << "," << a->cpu_n << " " << a->start << " " << time << endl;
            a->cpu_n++;
            if (a->IO_burst.size() != 0)
            {
                wait_q.push(make_pair(a, time + a->IO_burst.front()));
                a->IO_burst.pop();
            }
            else
            {
                max_com = max(max_com, time - a->arrival_time);
                sum_com += time - a->arrival_time;
                max_wait=max(max_wait,a->wait);
                sum_wait+=a->wait;

            }
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j ) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j ) << endl;
        cout << "Makespan: " << time << endl;
    }
    else if (algorithm == "sjf")
    {
        cout<<"Running SJF for "<<argv[2]<<endl;
        priority_queue<process *, vector<process *>, CompareProcess> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty())
        {
            while (current < process_arr.size() && time == process_arr[current]->arrival_time)
            {   
                process_arr[current]->start=time;
                ready_q.push(process_arr[current]);
                current++;
            }
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start=time;
                ready_q.push(c.first);
            }
            if (ready_q.empty())
            {
                time++;
                continue;
            }
            process *a = ready_q.top();
            ready_q.pop();
            int n = a->cpu_burst.front();
            a->wait+=time-a->start;
            a->start = time;
            if (a->cpu_n == 1)
            {
                a->initial_start = time;
            }
            a->cpu_burst.pop();
            while (n > 0)
            {
                time++;
                n--;
                while (current < process_arr.size() && time == process_arr[current]->arrival_time)
                {
                    process_arr[current]->start=time;
                    ready_q.push(process_arr[current]);
                    current++;
                }
                while (!wait_q.empty() && time == wait_q.top().second)
                {
                    pair<process *, int> c = wait_q.top();
                    c.first->start=time;
                    wait_q.pop();
                    ready_q.push(c.first);
                }
            }
            cout << "P" << a->p_n << "," << a->cpu_n << " " << a->start << " " << time << endl;
            a->cpu_n++;
            if (a->IO_burst.size() != 0)
            {
                wait_q.push(make_pair(a, time + a->IO_burst.front()));
                a->IO_burst.pop();
            }
            else
            {   
                max_wait=max(max_wait,a->wait);
                sum_wait+=a->wait;
                max_com = max(max_com, time - a->arrival_time);
                sum_com += time - a->arrival_time;
                
            }
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time << endl;
    }
    else if (algorithm == "pre")
    {
        cout<<"Running SRTF for "<<argv[2]<<endl;
        priority_queue<process *, vector<process *>, CompareProcess> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        process *cpu1_process = NULL;
        process *a;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty() || cpu1_process != NULL)
        {
            while (!wait_q.empty() && wait_q.top().second == time)
            {   
                wait_q.top().first->start=time;
                ready_q.push(wait_q.top().first);
                wait_q.pop();
            }
            while (current < process_arr.size() && process_arr[current]->arrival_time == time)
            {
                process_arr[current]->start=time;
                ready_q.push(process_arr[current]);
                current++;
            }
            if (cpu1_process != NULL && cpu1_process->cpu_burst.front() == 0)
            {
                cpu1_process->cpu_burst.pop();
                cout << "P" << cpu1_process->p_n << "," << cpu1_process->cpu_n << " " << cpu1_process->start << " " << time << endl;
                cpu1_process->cpu_n++;
                if (cpu1_process->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(cpu1_process, cpu1_process->IO_burst.front() + time));
                    cpu1_process->IO_burst.pop();
                }
                else
                {
                    max_wait=max(max_wait,cpu1_process->wait);
                    sum_wait+=cpu1_process->wait;
                    max_com = max(max_com, time - cpu1_process->arrival_time);
                    sum_com += time - cpu1_process->arrival_time;
                }
                cpu1_process = NULL;
            }
            if (!ready_q.empty())
            {
                a = ready_q.top();
                if (cpu1_process != NULL && a->cpu_burst.front() < cpu1_process->cpu_burst.front())
                {
                    ready_q.pop();
                    cout << "P" << cpu1_process->p_n << "," << cpu1_process->cpu_n << " " << cpu1_process->start << " " << time << endl;
                    ready_q.push(cpu1_process);
                    cpu1_process = a;
                    cpu1_process->wait+=time-cpu1_process->start;
                    if (cpu1_process->initial_start == -1)
                    {
                        cpu1_process->initial_start = time;
                    }
                    cpu1_process->start = time;
                }
                else if (cpu1_process == NULL)
                {
                    ready_q.pop();
                    cpu1_process = a;
                    cpu1_process->wait+=time-cpu1_process->start;
                    if (cpu1_process->initial_start == -1)
                    {
                        cpu1_process->initial_start = time;
                    }
                    cpu1_process->start = time;
                }
            }
            if (cpu1_process != NULL)
            {
                cpu1_process->cpu_burst.front()--;
            }
            time++;
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time - 1 << endl;
    }
    else if (algorithm == "round")
    {
        cout<<"Running Round Robin for "<<argv[2]<<endl;
        queue<struct process *> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        int quant = stoi(argv[3]);
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty())
        {
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start=time;
                ready_q.push(c.first);
            }
            while (current < process_arr.size() && process_arr[current]->arrival_time == time)
            {
                process_arr[current]->start=time;
                ready_q.push(process_arr[current]);
                current++;
            }
            if (ready_q.empty())
            {
                time++;
                continue;
            }
            process *a = ready_q.front();
            ready_q.pop();
            int n = a->cpu_burst.front();
            a->wait+=time-a->start;
            a->start = time;
            if (a->initial_start == -1)
            {
                a->initial_start = time;
            }
            if (n > quant)
            {
                for (int i = 0; i < quant; i++)
                {
                    time++;
                    while (current < process_arr.size() && process_arr[current]->arrival_time == time)
                    {   
                        process_arr[current]->start=time;
                        ready_q.push(process_arr[current]);
                        current++;
                    }
                    while (!wait_q.empty() && time == wait_q.top().second)
                    {
                        pair<process *, int> c = wait_q.top();
                        c.first->start=time;
                        wait_q.pop();
                        ready_q.push(c.first);
                    }
                }
                n = n - quant;
                cout << "P" << a->p_n << "," << a->cpu_n << " " << a->start << " " << time << endl;
                a->cpu_burst.front() = n;
                ready_q.push(a);
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    time++;
                    while (current < process_arr.size() && process_arr[current]->arrival_time == time)
                    {
                        process_arr[current]->start=time;
                        ready_q.push(process_arr[current]);
                        current++;
                    }
                    while (!wait_q.empty() && time == wait_q.top().second)
                    {
                        pair<process *, int> c = wait_q.top();
                        c.first->start=time;
                        wait_q.pop();
                        ready_q.push(c.first);
                    }
                }
                a->cpu_burst.pop();
                cout << "P" << a->p_n << "," << a->cpu_n << " " << a->start << " " << time << endl;
                a->cpu_n++;
                if (a->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(a, time + a->IO_burst.front()));
                    a->IO_burst.pop();
                }else{
                    max_wait=max(max_wait,a->wait);
                    sum_wait+=a->wait;
                    max_com = max(max_com, time - a->arrival_time);
                    sum_com += time - a->arrival_time;
                    
                }
            }
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time  << endl;
        
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration<double>(end - start);
    std::cout << "Run time of simulator: " << duration.count() << " seconds" << std::endl<<endl<<endl<<endl;

    return 0;
}
