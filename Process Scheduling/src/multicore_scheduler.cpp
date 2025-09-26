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
    int wait = 0;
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
    int max_wait = 0;
    int sum_wait = 0;
    vector<vector<int>> cpu1;
    vector<vector<int>> cpu2;

    auto start = std::chrono::high_resolution_clock::now();
    if (algorithm == "fifo")
    {
        cout<<"Running Multicore FIFO for "<<argv[2]<<endl;
        queue<struct process *> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        int n = 0, m = 0;
        process *a = NULL;
        process *b = NULL;
        bool cpu1_running = false;
        bool cpu2_running = false;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty() || cpu1_running == true || cpu2_running == true)
        {
            while (current < process_arr.size() && time == process_arr[current]->arrival_time)
            {
                process_arr[current]->start = time;
                ready_q.push(process_arr[current]);
                current++;
            }
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start = time;
                ready_q.push(c.first);
            }
            if (n == 0)
            {
                cpu1_running = false;
                if (a != NULL)
                {
                    cpu1.push_back({a->p_n, a->cpu_n - 1, a->start, time});
                    if (a->IO_burst.size() != 0)
                    {
                        wait_q.push(make_pair(a, time + a->IO_burst.front()));
                        a->IO_burst.pop();
                    }
                    else
                    {
                        max_wait = max(max_wait, a->wait);
                        sum_wait += a->wait;
                        max_com = max(max_com, time - a->arrival_time);
                        sum_com += time - a->arrival_time;
                    }
                    a = NULL;
                }
            }
            if (m == 0)
            {
                cpu2_running = false;
                if (b != NULL)
                {
                    cpu2.push_back({b->p_n, b->cpu_n - 1, b->start, time});
                    if (b->IO_burst.size() != 0)
                    {
                        wait_q.push(make_pair(b, time + b->IO_burst.front()));
                        b->IO_burst.pop();
                    }
                    else
                    {
                        max_wait = max(max_wait, b->wait);
                        sum_wait += b->wait;
                        max_com = max(max_com, time - b->arrival_time);
                        sum_com += time - b->arrival_time;
                    }
                    b = NULL;
                }
            }
            if (n == 0)
            {
                if (ready_q.empty())
                {
                    if (m > 0)
                    {
                        m--;
                    }
                    time++;
                    continue;
                }
                a = ready_q.front();
                ready_q.pop();
                n = a->cpu_burst.front();
                a->wait += time - a->start;
                a->start = time;
                a->cpu_burst.pop();
                a->cpu_n++;
                cpu1_running = true;
            }
            n--;
            if (m == 0)
            {
                if (ready_q.empty())
                {
                    time++;
                    continue;
                }
                b = ready_q.front();
                ready_q.pop();
                m = b->cpu_burst.front();
                b->wait += time - b->start;
                b->start = time;
                b->cpu_burst.pop();
                b->cpu_n++;
                cpu2_running = true;
            }

            m--;

            time++;
        }
        for (auto x : cpu1)
        {
            cout << "CPU1 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        for (auto x : cpu2)
        {
            cout << "CPU2 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time - 1 << endl;
    }
    else if (algorithm == "sjf")
    {
        cout<<"Running Multicore SJF for "<<argv[2]<<endl;
        priority_queue<process *, vector<process *>, CompareProcess> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        int n = 0, m = 0;
        process *a = NULL;
        process *b = NULL;
        bool cpu1_running = false;
        bool cpu2_running = false;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty() || cpu1_running == true || cpu2_running == true)
        {
            while (current < process_arr.size() && time == process_arr[current]->arrival_time)
            {
                process_arr[current]->start = time;
                ready_q.push(process_arr[current]);
                current++;
            }
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start = time;
                ready_q.push(c.first);
            }
            if (n == 0)
            {
                cpu1_running = false;
                if (a != NULL)
                {
                    cpu1.push_back({a->p_n, a->cpu_n - 1, a->start, time});
                    if (a->IO_burst.size() != 0)
                    {
                        wait_q.push(make_pair(a, time + a->IO_burst.front()));
                        a->IO_burst.pop();
                    }
                    else
                    {
                        max_wait = max(max_wait, a->wait);
                        sum_wait += a->wait;
                        max_com = max(max_com, time - a->arrival_time);
                        sum_com += time - a->arrival_time;
                    }
                    a = NULL;
                }
            }
            if (m == 0)
            {
                cpu2_running = false;
                if (b != NULL)
                {
                    cpu2.push_back({b->p_n, b->cpu_n - 1, b->start, time});
                    if (b->IO_burst.size() != 0)
                    {
                        wait_q.push(make_pair(b, time + b->IO_burst.front()));
                        b->IO_burst.pop();
                    }
                    else
                    {
                        max_wait = max(max_wait, b->wait);
                        sum_wait += b->wait;
                        max_com = max(max_com, time - b->arrival_time);
                        sum_com += time - b->arrival_time;
                    }
                    b = NULL;
                }
            }
            if (n == 0)
            {
                if (ready_q.empty())
                {
                    if (m > 0)
                    {
                        m--;
                    }
                    time++;
                    continue;
                }
                a = ready_q.top();
                ready_q.pop();
                n = a->cpu_burst.front();
                a->wait += time - a->start;
                a->start = time;
                a->cpu_burst.pop();
                a->cpu_n++;
                cpu1_running = true;
            }
            n--;
            if (m == 0)
            {
                if (ready_q.empty())
                {
                    time++;
                    continue;
                }
                b = ready_q.top();
                ready_q.pop();
                m = b->cpu_burst.front();
                b->wait += time - b->start;
                b->start = time;
                b->cpu_burst.pop();
                b->cpu_n++;
                cpu2_running = true;
            }

            m--;

            time++;
        }
        for (auto x : cpu1)
        {
            cout << "CPU1 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        for (auto x : cpu2)
        {
            cout << "CPU2 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time - 1 << endl;
    }
    else if (algorithm == "pre")
    {
        cout<<"Running MUlticore SRTF for "<<argv[2]<<endl;
        priority_queue<process *, vector<process *>, CompareProcess> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        int n = 0, m = 0;
        process *cpu1_process = NULL;
        process *cpu2_process = NULL;
        process *a;
        process *b;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty() || cpu1_process != NULL || cpu2_process != NULL)
        {

            while (current < process_arr.size() && time == process_arr[current]->arrival_time)
            {
                process_arr[current]->start = time;
                ready_q.push(process_arr[current]);
                current++;
            }
            while (!wait_q.empty() && time == wait_q.top().second)
            {
                pair<process *, int> c = wait_q.top();
                wait_q.pop();
                c.first->start = time;
                ready_q.push(c.first);
            }
            if (cpu1_process != NULL && cpu1_process->cpu_burst.front() == 0)
            {
                cpu1.push_back({cpu1_process->p_n, cpu1_process->cpu_n, cpu1_process->start, time});
                cpu1_process->cpu_n++;
                cpu1_process->cpu_burst.pop();
                if (cpu1_process->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(cpu1_process, cpu1_process->IO_burst.front() + time));
                    cpu1_process->IO_burst.pop();
                }
                else
                {
                    max_wait = max(max_wait, cpu1_process->wait);
                    sum_wait += cpu1_process->wait;
                    max_com = max(max_com, time - cpu1_process->arrival_time);
                    sum_com += time - cpu1_process->arrival_time;
                }
                cpu1_process = NULL;
            }
            if (cpu2_process != NULL && cpu2_process->cpu_burst.front() == 0)
            {
                cpu2.push_back({cpu2_process->p_n, cpu2_process->cpu_n, cpu2_process->start, time});
                cpu2_process->cpu_n++;
                cpu2_process->cpu_burst.pop();
                if (cpu2_process->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(cpu2_process, cpu2_process->IO_burst.front() + time));
                    cpu2_process->IO_burst.pop();
                }
                else
                {
                    max_wait = max(max_wait, cpu2_process->wait);
                    sum_wait += cpu2_process->wait;
                    max_com = max(max_com, time - cpu2_process->arrival_time);
                    sum_com += time - cpu2_process->arrival_time;
                }
                cpu2_process = NULL;
            }
            if (!ready_q.empty())
            {
                a = ready_q.top();
                if (cpu1_process != NULL && a->cpu_burst.front() < cpu1_process->cpu_burst.front() && cpu2_process != NULL)
                {
                    ready_q.pop();
                    ready_q.push(cpu1_process);
                    cpu1.push_back({cpu1_process->p_n, cpu1_process->cpu_n, cpu1_process->start, time});
                    cpu1_process = a;
                    cpu1_process->wait += time - cpu1_process->start;
                    cpu1_process->start = time;
                }
                else if (cpu1_process == NULL)
                {
                    ready_q.pop();
                    cpu1_process = a;
                    cpu1_process->wait += time - cpu1_process->start;
                    cpu1_process->start = time;
                }
            }
            if (cpu1_process != NULL)
            {
                cpu1_process->cpu_burst.front()--;
            }
            if (!ready_q.empty())
            {
                b = ready_q.top();
                if (cpu2_process != NULL && b->cpu_burst.front() < cpu2_process->cpu_burst.front())
                {
                    ready_q.pop();
                    ready_q.push(cpu2_process);
                    cpu2.push_back({cpu2_process->p_n, cpu2_process->cpu_n, cpu2_process->start, time});
                    cpu2_process = b;
                    cpu2_process->wait += time - cpu2_process->start;
                    cpu2_process->start = time;
                }
                else if (cpu2_process == NULL)
                {
                    ready_q.pop();
                    cpu2_process = b;
                    cpu2_process->wait += time - cpu2_process->start;
                    cpu2_process->start = time;
                }
            }
            if (cpu2_process != NULL)
            {
                cpu2_process->cpu_burst.front()--;
            }

            time++;
        }
        for (auto x : cpu1)
        {
            cout << "CPU1 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        for (auto x : cpu2)
        {
            cout << "CPU2 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time - 1 << endl;
    }
    else if (algorithm == "round")
    {
        cout<<"Running Multicore Round Robin for "<<argv[2]<<endl;
        queue<process *> ready_q;
        priority_queue<pair<process *, int>, vector<pair<process *, int>>, CompareWait> wait_q;
        int time = 0;
        int current = 0;
        int quant = stoi(argv[3]);
        int n = 0, m = 0;
        process *cpu1_process = NULL;
        process *cpu2_process = NULL;
        process *a;
        process *b;
        while (current < process_arr.size() || !ready_q.empty() || !wait_q.empty() || cpu1_process != NULL || cpu2_process != NULL)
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

            if (cpu1_process != NULL && cpu1_process->cpu_burst.front() == 0)
            {
                cpu1.push_back({cpu1_process->p_n, cpu1_process->cpu_n, cpu1_process->start, time});
                cpu1_process->cpu_n++;
                cpu1_process->cpu_burst.pop();
                if (cpu1_process->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(cpu1_process, cpu1_process->IO_burst.front() + time));
                    cpu1_process->IO_burst.pop();
                }else
                {
                    max_wait = max(max_wait, cpu1_process->wait);
                    sum_wait += cpu1_process->wait;
                    max_com = max(max_com, time - cpu1_process->arrival_time);
                    sum_com += time - cpu1_process->arrival_time;
                }
                cpu1_process = NULL;
                n = 0;
            }
            if (cpu2_process != NULL && cpu2_process->cpu_burst.front() == 0)
            {
                cpu2.push_back({cpu2_process->p_n, cpu2_process->cpu_n, cpu2_process->start, time});
                cpu2_process->cpu_n++;
                cpu2_process->cpu_burst.pop();
                if (cpu2_process->IO_burst.size() != 0)
                {
                    wait_q.push(make_pair(cpu2_process, cpu2_process->IO_burst.front() + time));
                    cpu2_process->IO_burst.pop();
                }else
                {
                    max_wait = max(max_wait, cpu2_process->wait);
                    sum_wait += cpu2_process->wait;
                    max_com = max(max_com, time - cpu2_process->arrival_time);
                    sum_com += time - cpu2_process->arrival_time;
                }
                cpu2_process = NULL;
                m = 0;
            }
            if (n == quant && cpu1_process != NULL)
            {
                n = 0;
                cpu1.push_back({cpu1_process->p_n, cpu1_process->cpu_n, cpu1_process->start, time});
                cpu1_process->start=time;
                ready_q.push(cpu1_process);
                cpu1_process = NULL;
            }
            if (m == quant && cpu2_process != NULL)
            {
                m = 0;
                cpu2.push_back({cpu2_process->p_n, cpu2_process->cpu_n, cpu2_process->start, time});
                cpu2_process->start=time;
                ready_q.push(cpu2_process);
                cpu2_process = NULL;
            }
            if (!ready_q.empty())
            {
                a = ready_q.front();
                if (cpu1_process != NULL && n == quant)
                {
                    ready_q.pop();
                    cpu1.push_back({cpu1_process->p_n, cpu1_process->cpu_n, cpu1_process->start, time});
                    cpu1_process->start=time;
                    ready_q.push(cpu1_process);

                    cpu1_process = a;
                    cpu1_process->wait += time - cpu1_process->start;
                    cpu1_process->start=time;
                }
                else if (cpu1_process == NULL)
                {
                    ready_q.pop();
                    cpu1_process = a;
                    cpu1_process->wait += time - cpu1_process->start;
                    cpu1_process->start=time;
                }
            }
            if (cpu1_process != NULL)
            {
                n++;
                cpu1_process->cpu_burst.front()--;
            }
            if (!ready_q.empty())
            {
                b = ready_q.front();
                if (cpu2_process != NULL && m == quant)
                {
                    ready_q.pop();
                    cpu2.push_back({cpu2_process->p_n, cpu2_process->cpu_n, cpu2_process->start, time});
                    cpu2_process->start=time;
                    ready_q.push(cpu2_process);

                    cpu2_process = b;
                    cpu2_process->wait += time - cpu2_process->start;
                    cpu2_process->start=time;
                }
                else if (cpu2_process == NULL)
                {
                    ready_q.pop();
                    cpu2_process = b;
                    cpu2_process->wait += time - cpu2_process->start;
                    cpu2_process->start=time;
                }
            }
            if (cpu2_process != NULL)
            {
                cpu2_process->cpu_burst.front()--;
                m++;
            }

            time++;
        }
        for (auto x : cpu1)
        {
            cout << "CPU1 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        for (auto x : cpu2)
        {
            cout << "CPU2 " << "P" << x[0] << "," << x[1] << " " << x[2] << " " << x[3] << endl;
        }
        cout << "Maximum completion time: " << max_com << endl;
        cout << "Average completion time: " << sum_com / (j) << endl;
        cout << "Maximum waiting time: " << max_wait << endl;
        cout << "Average waiting time: " << sum_wait / (j) << endl;
        cout << "Makespan: " << time - 1 << endl;
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration<double>(end - start);
    std::cout << "Run time of simulator: " << duration.count() << " seconds" << std::endl<<endl<<endl<<endl;
    return 0;
}
