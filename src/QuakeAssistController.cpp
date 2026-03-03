#include "QuakeAssistController.h"
#include <iostream>
#include <sstream>

QuakeAssistController::QuakeAssistController()
    : teams(nullptr),
      teamCount(0),
      supplyQueue(4),
      rescueQueue(4) {
}

QuakeAssistController::~QuakeAssistController() {
    delete[] teams;
}

bool QuakeAssistController::parseAndExecute(const std::string& line) {
    //Read the input file line by line and execute realtime.
    std::istringstream iss(line);
    std::string command;
    iss >> command; //get the command

    //for command initteams
    if (command == "INIT_TEAMS"){
        int numTeams;
        if (iss >> numTeams){
            return handleInitTeams(numTeams);
        }
    }
    //for command setteamcapacity
    else if (command == "SET_TEAM_CAPACITY"){
        int teamId , capacity;
        if (iss >> teamId >> capacity){
            return handleSetTeamCapacity(teamId,capacity);
        }
    }
    //for command addsupply
    else if (command == "ADD_SUPPLY"){
        std::string id,city,supplyType;
        int amount,emergencyLevel;
        if (iss >> id >> city >> supplyType >> amount >> emergencyLevel){
            return handleAddSupply(id,city,supplyType,amount,emergencyLevel);
        }
    }
    //for command addrescue
    else if (command == "ADD_RESCUE"){
        std::string id,city,risk;
        int numPeople, emergencyLevel;
        if (iss >> id >>city >> numPeople >> risk >> emergencyLevel ){
            return handleAddRescue(id,city,numPeople,risk,emergencyLevel);
        }
    }
    //for command removerequest
    else if (command == "REMOVE_REQUEST"){
        std::string id;
        if(iss >> id){
            return handleRemoveRequest(id);
        }
    }
    //for command handleemergency
    else if (command == "HANDLE_EMERGENCY"){
        int teamId,k;
        if (iss >> teamId >> k){
            return handleHandleEmergency(teamId,k);
        }
    }
    //for command dispatchteam
    else if (command == "DISPATCH_TEAM"){
        int teamId;
        if (iss >>teamId){
            return handleDispatchTeam(teamId);
        }
    }
    //for command printqueues
    else if (command == "PRINT_QUEUES"){
        printQueues();
        return true;
    }
    //for command printteam
    else if (command == "PRINT_TEAM"){
        int teamId;
        if (iss >> teamId){
            printTeam(teamId);
            return true;
        }
    }
    //for command clear
    else if (command == "CLEAR"){
        clear();
        return false; //program should stop
    }
    //for other commands give error message
    else{
        std::cout << "Error: Unknown command '" << command << "'." << std::endl;
    }
    return true;
}

bool QuakeAssistController::initializeTeams(int numTeams) {
    //Create a team array and initialize it with teams.
    delete[] teams;//clean old teams 
    teams=new Team[numTeams];
    teamCount=numTeams;
    //give teams id
    for (int i=0; i<numTeams; i++){
        teams[i].setId(i);
    }
    std::cout << "Initialized " << numTeams << " teams." << std::endl;
    return true;
}

int QuakeAssistController::findTeamIndexById(int teamId) const {
    //Find the index of the team using teamId.
    for(int i=0; i<teamCount; i++){
        if(teams[i].getId()==teamId){
            return i;
        }
    }
    return -1;
}

bool QuakeAssistController::handleSetTeamCapacity(int teamId, int capacity) {
    //Find the index of team in the array, update the capacity value of the team.
    int index=findTeamIndexById(teamId);
    if (index == -1){
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }
    //update teams max capacity
    teams[index].setMaxLoadCapacity(capacity);
    std::cout << "Team " << teamId << " capacity set to " << capacity << "." << std::endl;
    return true;
}

bool QuakeAssistController::handleAddSupply(const std::string& id,
                                            const std::string& cityStr,
                                            const std::string& supplyTypeStr,
                                            int amount,
                                            int emergencyLevel) {
    //Create new supply request, and add it to the SUPPLY queue.
    Request req(id,cityStr,supplyTypeStr,amount,emergencyLevel);
    if (supplyQueue.enqueue(req)){ //add to supply queue
        std::cout << "Request " << id << " added to SUPPLY queue." << std::endl;
        return true;  
    }
    return false;
}

bool QuakeAssistController::handleAddRescue(const std::string& id,
                                            const std::string& cityStr,
                                            int numPeople,
                                            const std::string& riskStr,
                                            int emergencyLevel) {
    //Create new rescue request, and add it to the RESCUE queue.
    Request req(id,cityStr,numPeople,riskStr,emergencyLevel);
    if(rescueQueue.enqueue(req)){ //add to rescue queue
        std::cout << "Request " << id << " added to RESCUE queue." << std::endl;
        return true;
    }
    return false;
}

bool QuakeAssistController::handleRemoveRequest(const std::string& id) {
    //Remove request using request ID from request(SUPPLY, RESCUE) queue. 
    if (supplyQueue.removeById(id)){ //if it is in the supply queue
        std::cout << "Request " << id << " removed from queues." << std::endl;
        return true;
    }
    if (rescueQueue.removeById(id)){ //if it is in the rescue queue
        std::cout << "Request " << id << " removed from queues." << std::endl;
        return true;
    }
    //give error if it is not in the both queue
    std::cout << "Error: Request " << id << " not found." << std::endl;
    return true;
}

bool QuakeAssistController::handleHandleEmergency(int teamId, int k) {
    // TODO: Implement:
    // 1) Find team by id.
    // 2) For up to k steps:
    //    - Look at front of supplyQueue and rescueQueue using peek().
    //    - Use Request::computeEmergencyScore() to decide which to take.
    //    - If both empty -> break.
    //    - Try teams[teamIdx].tryAssignRequest(chosenRequest).
    //       * If this returns false, print overload message and
    //         call teams[teamIdx].rollbackMission(supplyQueue, rescueQueue),
    //         then break.
    //       * Else, dequeue chosen request from its queue and continue.
    int index=findTeamIndexById(teamId);
    if (index == -1){
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }
    Team& team =teams[index];
    int assignedSupply = 0, assignedRescue=0;
    //assign at most k request
    for (int i=0; i<k; i++){
        Request frontSupply,frontRescue;
        bool supply=supplyQueue.peek(frontSupply);
        bool rescue=rescueQueue.peek(frontRescue);

        //which request is urgent check
        Request chosenRequest;
        bool chosenSupply=false;
        //compare emergency scores
        if (supply && rescue){
            int scoreSupply = frontSupply.computeEmergencyScore();
            int scoreRescue = frontRescue.computeEmergencyScore();
            
            if (scoreSupply > scoreRescue){
                chosenRequest=frontSupply;
                chosenSupply=true;
            }else if (scoreSupply<scoreRescue){
                chosenRequest=frontRescue;
                chosenSupply=false;
            }else{
                //if scores are equal rescue is int the priority
                chosenRequest=frontRescue;
                chosenSupply=false;
            }
        }else if (supply){
            //only supply 
            chosenRequest=frontSupply;
            chosenSupply=true;
        }else if (rescue){
            //only rescue
            chosenRequest=frontRescue;
            chosenSupply=false;
        }else{
            break;
        }
        //assign the request
        if (!team.tryAssignRequest(chosenRequest)){
            std::cout << "Overload on Team " << teamId << ": rolling back mission." << std::endl;
            team.rollbackMission(supplyQueue,rescueQueue);
            break;
        }
        //remove the request 
        Request temp;
        if (chosenSupply){
            supplyQueue.dequeue(temp);
            assignedSupply++;
        }else{
            rescueQueue.dequeue(temp);
            assignedRescue++;
        }
    }
    //print what we did
    int totalAssigned=assignedSupply+assignedRescue;
    if (totalAssigned>0){
        std::cout << "Team " << teamId << " assigned " << totalAssigned << " requests (" << assignedSupply << " SUPPLY, " << assignedRescue << " RESCUE), total workload " << team.getCurrentWorkload() << "." << std::endl;
    }
    //(void)teamId;
    //(void)k;
    return true;
}

bool QuakeAssistController::handleDispatchTeam(int teamId) {
    int index = findTeamIndexById(teamId);
    if (index == -1) {
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return true;
    }
    Team& t = teams[index];
    if (!t.hasActiveMission()) {
        std::cout << "Error: Team " << teamId << " has no active mission." << std::endl;
        return true;
    }
    int workload = t.getCurrentWorkload();
    std::cout << "Team " << teamId << " dispatched with workload " << workload << "." << std::endl;
    t.clearMission();
    return true;
}

void QuakeAssistController::printQueues() const {
    //Print queues.
    std::cout << "SUPPLY QUEUE:" << std::endl;
    //print request in supply queue
    const Request* supplyData =supplyQueue.getData();
    int front = supplyQueue.getFrontIndex();
    int count = supplyQueue.getCount();
    int capacity = supplyQueue.getCapacity();

    for (int i=0; i<count; i++){
        int index = (front+i) % capacity;
        const Request& req =supplyData[index];
        std::cout << req.getId() << " " << req.getCity() << " " << req.getSupplyType() << " " << req.getAmount() << " " << req.getEmergencyLevel() <<std::endl;
    }
    std::cout << "RESCUE QUEUE:" << std::endl;
    //print request in recuse queue
    const Request* rescueData=rescueQueue.getData();
    front =rescueQueue.getFrontIndex();
    count =rescueQueue.getCount();
    capacity=rescueQueue.getCapacity();

    for (int i=0; i<count; i++){
        int index = (front+i) % capacity;
        const Request& req =rescueData[index];
        std::cout << req.getId() << " " << req.getCity() << " " << req.getNumPeople() << " " << req.getRisk() << " " << req.getEmergencyLevel() << std::endl;
    }
}

void QuakeAssistController::printTeam(int teamId) const {
    //Print team data using teamId.
    int index = findTeamIndexById(teamId);
    if (index == -1){
        std::cout << "Error: Team " << teamId << " not found." << std::endl;
        return;
    }
    std::cout << "TEAM " << teamId << " STACK:" << std::endl;
    //get teams mission stack
    const MissionStack& stack=teams[index].getMissionStack();
    const Request* stackData =stack.getData();
    int topIndex=stack.getTopIndex();
    //print stack backwards
    for (int i = topIndex; i>=0; i--){
        const Request& req=stackData[i];

        if(req.getType() == "SUPPLY"){
            std::cout << req.getId() << " " <<req.getCity() << " " << req.getSupplyType() << " " << req.getAmount() << " " << req.getEmergencyLevel() << std::endl;
        }else {
            std::cout << req.getId() << " " << req.getCity() << " " << req.getNumPeople() << " " << req.getRisk() << " " << req.getEmergencyLevel() << std::endl;
        }
    }
}

void QuakeAssistController::clear() {
    //Clear data.
    supplyQueue.clear();
    rescueQueue.clear();
    for (int i=0; i<teamCount; i++){
        teams[i].clearMission();
    }
    std::cout << "System cleared." << std::endl;
}

bool QuakeAssistController::handleInitTeams(int numTeams) {
    if (numTeams <= 0) {
        std::cout << "Error: Invalid number of teams." << std::endl;
        return true;
    }
    //create arrays 
    delete[] teams;  //clean olds
    teams = new Team[numTeams];
    teamCount = numTeams;
    //give ids to each team
    for (int i = 0; i < numTeams; i++) {
        teams[i].setId(i);
    }
    std::cout << "Initialized " << numTeams << " teams." << std::endl;
    return true;
}
