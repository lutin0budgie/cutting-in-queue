#include <iostream>
#include <vector>
using namespace std;

class Job
{
private:
  string name;
  int priority;

public:
  Job(string n, int p) : name(n), priority(p) {}

  void execute()
  {
    cout << "Running the job with name "
         << name
         << " and priority "
         << priority << endl;
  }

  string getName()
  {
    return name;
  }

  int getPriority()
  {
    return priority;
  }

  // comparison operator for max heap, higher priority is "greater"
  bool operator<(const Job& other) const{
    return priority < other.priority; //heap will use this to order stuff 
  }
};

class MaxHeap{
  private:
    vector<Job> heap; //actual heap w the jobs in it 

    void heapifyUp(int index){
      while (index > 0){
        int parent = (index-1)/2; //parent node
        if (heap[parent] < heap[index]){ //if parent priority is less, swap it
          swap(heap[parent], heap[index]);
          index = parent;
        }else{
          break;
        }
      }
    }

    void heapifyDown(int index){
      int n = heap.size();
      while (true){
        int left = 2* index + 1;
        int right= 2* index + 2;
        int largest = index;

        if(left<n && heap[largest] < heap[left]) largest = left;
        if(right<n && heap[largest] < heap[right]) largest = right;

        if(largest!= index){
          swap(heap[index], heap[largest]);
          index = largest;
        }else{
          break;
        }
      }
    }


  public:
    void insert(const Job& job){
      heap.push_back(job); // add new job to end
      heapifyUp(heap.size() - 1); //bubble up to correct position
    }


    Job takeOutMax(){
      if (heap.empty()) throw runtime_error ("Heap is empty");
      Job maxJob = heap[0]; //root has max priority job 
      heap[0] = heap.back(); //move last job to the root
      heap.pop_back(); //remove last
      if (!heap.empty()) heapifyDown(0); //fix heap if it's not empty
      return maxJob; //return job with highest priority
    
    }

    bool isEmpty() const{
      return heap.empty(); 
    }
};


class PriorityQueue{
  private:
    MaxHeap heap; //just uses MaxHeap of Job
  public:
    void insert(const Job& job){
      heap.insert(job);
    }
    Job takeOutMax(){
      return heap.takeOutMax(); 
    }
    bool isEmpty() const{
      return heap.isEmpty();
    }

};


class JobQueue{
  private:
    PriorityQueue pq; //will hold all the jobs
  public:
    void insert(const Job& job){
      pq.insert(job);
    }
    void runHighestPriority(){
      if (!pq.isEmpty()){
        Job job = pq.takeOutMax();
        job.execute();
      } else{
        cout<<"No jobs to run"<<endl;
      }
    }
};


