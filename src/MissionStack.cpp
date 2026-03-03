#include "MissionStack.h"
#include <new>     // for std::nothrow

MissionStack::MissionStack()
    : data(nullptr),
      capacity(0),
      top(-1) {
    resize(4);
}

MissionStack::MissionStack(int initialCapacity)
    : data(nullptr),
      capacity(0),
      top(-1) {
    if (initialCapacity < 1) {
        initialCapacity = 4;
    }
    resize(initialCapacity);
}

MissionStack::~MissionStack() {
    delete[] data;
}

bool MissionStack::isEmpty() const {
    return top == -1;
}

int MissionStack::size() const {
    return top + 1;
}

bool MissionStack::push(const Request& req) {
    //Implement push function as explained in the PDF.
    //check if stack is full
    if (top >= capacity-1){
        //double the capacity
        if (!resize(capacity *2)){
            return false;
        }
    }
    //move top up and add new request
    top++;
    data[top]=req;
    return true;
    //(void)req;
    
}

bool MissionStack::pop(Request& outReq) {
    //Implement pop function as explained in the PDF.
    //check if stack is empty
    if (isEmpty()){
        return false;
    }
    //get the top item and move top down
    outReq=data[top];
    top--;
    return true;
    //(void)outReq;
}

bool MissionStack::peek(Request& outReq) const {
    //Implement peek function as explained in the PDF.
    //check if stack is empty
    if (isEmpty()){
        return false;
    }
    //look at top item not remove
    outReq=data[top];
    return true;
}

void MissionStack::clear() {
    top = -1;
}

bool MissionStack::resize(int newCapacity) {
    //Implement resize function as explained in the PDF.
    //newcapacity cannot be smaller than capacity
    if (newCapacity <= capacity){
        return false;
    }
    //try to asssign new memory
    Request* newData= new (std::nothrow) Request[newCapacity];
    if (!newData){
        return false;
    }
    //copy items to new array
    for (int i=0; i <=top; i++){
        newData[i]=data[i];
    }
    //clean old memory and use new
    delete[] data;
    data=newData;
    capacity=newCapacity;
    return true;
}
