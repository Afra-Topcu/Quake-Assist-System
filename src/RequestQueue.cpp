#include "RequestQueue.h"
#include <new> // for std::nothrow

RequestQueue::RequestQueue()
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    // start with a small default capacity
    resize(4);
}

RequestQueue::RequestQueue(int initialCapacity)
    : data(nullptr),
      capacity(0),
      front(0),
      rear(0),
      count(0) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

RequestQueue::~RequestQueue() {
    delete[] data;
}

bool RequestQueue::isEmpty() const {
    return count == 0;
}

bool RequestQueue::isFull() const {
    return count == capacity;
}

int RequestQueue::size() const {
    return count;
}

int RequestQueue::nextIndex(int idx) const {
    if (capacity == 0) return 0;
    return (idx + 1) % capacity;
}

bool RequestQueue::enqueue(const Request& req) {
    //Implement enqueue function as explained in the PDF.
    if (isFull()){ //if queue is full make bigger
        if (!resize(capacity *2)){
            return false;
        }
    }
    //move pointer to next
    rear=nextIndex(rear);
    data[rear]=req;
    count++;
    //for first item front should point
    if (count==1){
        front=rear;
    }
    return true;

    //(void)req; // suppress unused warning until implemented
    //return false;
}

bool RequestQueue::dequeue(Request& outReq) {
    //Implement dequeue function as explained in the PDF.
    if (isEmpty()){
        return false;
    }
    //get front position
    outReq=data[front];
    //move next
    front =nextIndex(front);
    count--;
    return true;
    //(void)outReq; // suppress unused warning until implemented
    //return false;
}

bool RequestQueue::peek(Request& outReq) const {
    //Implement peek function as explained in the PDF.
    if (isEmpty()){
        return false;
    }
    //copt front request
    outReq=data[front];
    return true;
}

void RequestQueue::clear() {
    front = 0;
    rear = 0;
    count = 0;
}

bool RequestQueue::removeById(const std::string& id) {
    //Implement removeById function as explained in the PDF.
    if (isEmpty()){
        return false;
    }
    //check all request int he queue
    int current=front;
    for (int i=0; i<count; i++){
        if (data[current].getId()==id){
            //found it then remove it
            //shift al requests
            for (int j=i; j < count-1; j++){
                int currentIndex = (front + j) % capacity;
                int nextIndex = (front + j + 1) % capacity;
                data[currentIndex] = data[nextIndex];
            }
            //update count and rear pointer
            count--;
            rear =(front+count-1) % capacity;
            //if queue is empty reset pointers
            if (count ==0){
                front = rear = 0;
            }
            return true;
        }
        //move next request
        current = nextIndex(current);
    }
    return false;
    //(void)id; // suppress unused warning until implemented
}

bool RequestQueue::resize(int newCapacity) {
    //Implement resize function as explained in the PDF.
    //newcapacity have to be larger than capacity
    if (newCapacity <= capacity){
        return false;
    }
    //assign to new array
    Request* newData= new (std::nothrow) Request[newCapacity];
    if (!newData){
        return false;
    }
    //copy all items from old one
    if (!isEmpty()){
        int current=front;
        for (int i=0; i<count; i++){
            newData[i]=data[current];
            current=nextIndex(current);
        }
    }
    //clean ld one
    delete[] data;
    data=newData;
    front=0;
    rear=count > 0 ? count-1 :0;
    capacity =newCapacity;

    return true;
}
