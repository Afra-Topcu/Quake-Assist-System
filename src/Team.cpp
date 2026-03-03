#include "Team.h"

Team::Team()
    : teamID(-1),
      maxLoadCapacity(0),
      currentWorkload(0),
      missionStack(4) {
}

Team::Team(int id, int maxLoad)
    : teamID(id),
      maxLoadCapacity(maxLoad),
      currentWorkload(0),
      missionStack(4) {
}

int Team::getId() const {
    return teamID;
}

int Team::getMaxLoadCapacity() const {
    return maxLoadCapacity;
}

int Team::getCurrentWorkload() const {
    return currentWorkload;
}

void Team::setId(int id) {
    teamID = id;
}

void Team::setMaxLoadCapacity(int maxLoad) {
    maxLoadCapacity = maxLoad;
}

bool Team::hasActiveMission() const {
    return !missionStack.isEmpty();
}

bool Team::tryAssignRequest(const Request& req) {
    //Implement tryAssignRequest function as explained in the PDF.
    //calculate how much work this request
    int additionalWorkload =req.computeWorkloadContribution();
    //check overload 
    if (currentWorkload + additionalWorkload > maxLoadCapacity){
        return false; //overload
    }
    //add request to mission stack 
    if (missionStack.push(req)){
        //update current workload
        currentWorkload += additionalWorkload;
        return true; 
    }
    return false;
    //(void)req;
    
}

void Team::rollbackMission(RequestQueue& supplyQueue, RequestQueue& rescueQueue) {
    //Implement rollbackMission function as explained in the PDF.
    MissionStack temp;
    Request req;
    //add to temp
    while (missionStack.pop(req)){
        temp.push(req);
    }
    //take requests from temporary stack
    while (temp.pop(req)){
        if (req.getType() == "SUPPLY"){
            supplyQueue.enqueue(req);
        } else if (req.getType() == "RESCUE"){
            rescueQueue.enqueue(req);
        }
        //reduce teams workload
        currentWorkload -= req.computeWorkloadContribution();
    }
    //(void)supplyQueue;
    //(void)rescueQueue;
}

void Team::clearMission() {
    missionStack.clear();
    currentWorkload = 0;
}

const MissionStack& Team::getMissionStack() const {
    return missionStack;
}
