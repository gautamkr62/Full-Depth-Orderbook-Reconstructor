#ifndef TRADING_SYSTEM_CPU_AFFINITY_HPP
#define TRADING_SYSTEM_CPU_AFFINITY_HPP
// This is entire the cpu_affinity logic at one place. 
// We can change affinity of a thread. 

// Added cpu_affinity.hpp

#include <pthread.h>
#include <sched.h>
#include <iostream>
#include <cstring>
#include <unistd.h> 
namespace Trading
{

    class CPUAffinityManager
    {
    private:
        int preferred_core_;
        bool affinity_enabled_;

    public:
        // Constructor.
        CPUAffinityManager(int core = -1) : preferred_core_(core), affinity_enabled_(false) {}

        // Implement how will you set the core for this function?

        bool setThreadAffinity(){
            return setThreadAffinity(preferred_core_);
        }

        bool setThreadAffinity(int cpu_core){
            if (cpu_core < 0 || cpu_core >= getNumCPUs()){
                std::cerr << "Invalid CPU core: " << cpu_core << std::endl;
                return false;
            }

            cpu_set_t cpuset;
            // This put all bits zero.
            CPU_ZERO(&cpuset);
            // set our cpu core to cpuset
            CPU_SET(cpu_core, &cpuset);

            pthread_t current_thread = pthread_self();
            // set this thread to a particular core.
            int result = pthread_setaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset);

            if (result != 0){
                std::cerr << "Failed to set CPU affinity to core " << cpu_core
                          << ". Error: " << strerror(result) << std::endl;
                affinity_enabled_ = false;
                return false;
            }
            std::cout << "[CPU Affinity] Successfully pinned thread to core " << cpu_core << std::endl;
            affinity_enabled_ = true;

            // Step 4: Verify it worked
            verifyAffinity();
            return true;
        }

        void verifyAffinity() const {
            cpu_set_t cpuset;
            CPU_ZERO(&cpuset);
            pthread_t current_thread = pthread_self();
            
            if (pthread_getaffinity_np(current_thread, sizeof(cpu_set_t), &cpuset) == 0) {
                std::cout << "[CPU Affinity] Thread can run on cores: ";
                for (int i = 0; i < getNumCPUs(); i++) {
                    if (CPU_ISSET(i, &cpuset)) {
                        std::cout << i << " ";
                    }
                }
                std::cout << std::endl;
            }
        }


        static int getNumCPUs(){
            return sysconf(_SC_NPROCESSORS_ONLN);
        }

        bool isAffinityEnabled() const { return affinity_enabled_; }
        int getCurrentCore() const { return preferred_core_; }

    };

};

# endif 