#include <iostream>
#include <vector>
#include "job.hpp"

using namespace std;



int main(){
  JobQueue jobQueue;

  Job jobA("This is job a", 5);
  Job jobB("This is job b", 2);
  Job jobC("This is job c", 9);
  Job jobD("This is job d", 8);
  Job jobE("This is job e", 1);

  jobQueue.insert(jobA);
  jobQueue.insert(jobB);
  jobQueue.insert(jobC);
  jobQueue.insert(jobD);
  jobQueue.insert(jobE);

  jobQueue.runHighestPriority(); // Runs jobC (priority 9)
  jobQueue.runHighestPriority(); // Runs jobD (priority 8)
  jobQueue.runHighestPriority(); // Runs jobA (priority 5)
  jobQueue.runHighestPriority(); // Runs jobB (priority 2)
  jobQueue.runHighestPriority(); // Runs jobE (priority 1)
}