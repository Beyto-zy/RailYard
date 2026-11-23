#include "Yard.h"
#include <iostream>

// ---------------------------------------------------------------- track names (GIVEN)

std::string trackName(int track)
{
    if (track == TRACK_A)
        return "A";
    if (track == TRACK_D)
        return "D";
    if (track == TRACK_L)
        return "L";
    return "S" + std::to_string(track);
}

bool parseTrack(const std::string &name, int &track)
{
    if (name == "A")
        track = TRACK_A;
    else if (name == "D")
        track = TRACK_D;
    else if (name == "L")
        track = TRACK_L;
    else
    {
        if (name.size() < 2 || name.size() > 5 || name[0] != 'S' || name[1] == '0')
            return false;
        int number = 0;
        for (std::string::size_type i = 1; i < name.size(); ++i)
        {
            if (name[i] < '0' || name[i] > '9')
                return false;
            number = number * 10 + (name[i] - '0');
        }
        track = number;
    }
    return true;
}

// ---------------------------------------------------------------- Yard

Yard::Yard(int _numSidings, int _sidingCapacity, int _loopCapacity)
    : sidings(nullptr), numSidings(_numSidings), sidingCapacity(_sidingCapacity),
      loopCapacity(_loopCapacity), trainSize(0), departed(0), moves(0)
{   
    if(numSidings > 0) sidings = new WagonStack[numSidings];
    // TODO: Allocate numSidings empty sidings.
}

Yard::~Yard()
{
    delete[] sidings;
    sidings = nullptr;
    // TODO: Free the array of sidings. This must also work for a yard that is not built.
}

Yard::Yard(const Yard &other)
    : sidings(nullptr), numSidings(0), sidingCapacity(0), loopCapacity(0),
      trainSize(0), departed(0), moves(0)
{
    // TODO: Deep copy: every siding, the loop, the arrival track and all counters.
    //  A copy of a yard that is not built is not built.
    this->numSidings = other.numSidings;
    this->sidingCapacity = other.sidingCapacity;
    this->loopCapacity = other.loopCapacity;
    this->trainSize = other.trainSize;
    this->departed = other.departed;
    this->moves = other.moves;
    loop = other.loop;
    arrival = other.arrival;
    sidings = nullptr;

    if(other.sidings != nullptr && numSidings > 0){
        sidings = new WagonStack[numSidings];
        for(int i = 0; i < numSidings; i++){
            sidings[i] = other.sidings[i];
        }
    }      
}

Yard &Yard::operator=(const Yard &other)
{
    // TODO: Deep copy. The old sidings must not leak, y = y must change nothing, and it
    //  must work when other (or *this) is not built.
    if (this == &other) return *this;
    delete[] sidings;
    sidings = nullptr;

    this->numSidings = other.numSidings;
    this->sidingCapacity = other.sidingCapacity;
    this->loopCapacity = other.loopCapacity;
    this->trainSize = other.trainSize;
    this->departed = other.departed;
    this->moves = other.moves;
    loop = other.loop;
    arrival = other.arrival;
    sidings = nullptr;

    if(other.sidings != nullptr && numSidings > 0){
        sidings = new WagonStack[numSidings];
        for(int i = 0; i < numSidings; i++){
            sidings [i] = other.sidings[i];
        }
    }
    return *this;
}

bool Yard::hasTrack(int track) const
{   

    // TODO: A, D, the sidings 1 .. numSidings, and L only if loopCapacity > 0.
    if(track == TRACK_A || track == TRACK_D) return true;
    if(track == TRACK_L && loopCapacity > 0) return true;
    if(track >= 1 && track <= numSidings){
        return true;
    }
    return false;
}

bool Yard::isIdle() const
{
    if (!isBuilt()) return true;
    for(int i = 0; i < numSidings; i++){
        if(!sidings[i].isEmpty()) return false;
    }
    if(!arrival.isEmpty() || !loop.isEmpty()) return false;
    // TODO: true if A, every siding and the loop are empty.
    return true;
}

bool Yard::isAssembled() const
{
    // TODO: true if a train has arrived and all of its wagons are in D.
    if(trainSize == 0) return false;
    if(trainSize > 0 && trainSize == departed) return true;
    return false;
}

void Yard::loadTrain(const int *wagons, int n)
{
    // TODO: The wagons enter A in the given order (wagons[0] is the front).
    //  trainSize = n, departed = 0, moves = 0.
    if(!isIdle() || !isBuilt() || sidings == nullptr) return;

    arrival.clear();
    departed = 0;
    moves = 0;
    trainSize = n;
    for(int i = 0; i < n; i++){
        arrival.enqueue(wagons[i]);
    }
    return;
}

bool Yard::movable(int track, int &wagon) const
{
    if(!hasTrack(track) || track == TRACK_D) return false; 
    
    if(track == TRACK_A) return arrival.peek(wagon);

    if(track == TRACK_L) return loop.peek(wagon);

    return sidings[track - 1].peek(wagon);
    // TODO: The front of A or L, or the top of a siding. false if there is none.
}

MoveResult Yard::check(int from, int to) const
{
    if(!hasTrack(from) || !hasTrack(to)) return NO_SUCH_TRACK; 
    if (from == TRACK_D || to == TRACK_A || from == to) return ILLEGAL_MOVE;
    int wagon;


    if(!movable(from, wagon)) return SOURCE_EMPTY;

    if(to == TRACK_D){
        if(wagon != nextWagon()) return WRONG_WAGON;
    }

    if(to == TRACK_L){
        if(loop.size() >= loopCapacity) return TARGET_FULL;
    } 

    if(to >= 1 && sidings[to - 1].size() >= sidingCapacity) return TARGET_FULL;

    return MOVE_OK;
    // TODO: The checks in the order of MoveResult (Section 1.2):
    //   1. both tracks exist in this yard          -> NO_SUCH_TRACK
    //   2. not from D, not to A, not from == to    -> ILLEGAL_MOVE
    //   3. there is a wagon on 'from'              -> SOURCE_EMPTY
    //   4. to D: the wagon is nextWagon()          -> WRONG_WAGON
    //   5. to a siding or the loop: it has room    -> TARGET_FULL
    
}

MoveResult Yard::move(int from, int to)
{
    MoveResult res = check(from, to);
    if(res != MOVE_OK) return res;

    int wagon;

    if(from == TRACK_A){ 
        arrival.dequeue(wagon);
    }
    else if(from == TRACK_L){
        loop.dequeue(wagon);
    }

    else{
        sidings[from - 1].pop(wagon);
    }
    
    if(to == TRACK_D) departed++;
    else if(to == TRACK_L){
        loop.enqueue(wagon);
    } 

    else{
        sidings[to - 1].push(wagon);
    } 

    moves++;
    return MOVE_OK;
    // TODO: If check(from, to) is not MOVE_OK, return it and change nothing.
    //  Otherwise take the wagon from 'from', put it on 'to' (for D: departed grows
    //  by one), count the move and return MOVE_OK.
    
}

// GIVEN. A is printed from the front, a siding from the bottom, L from the front.
void Yard::print() const
{
    std::cout << "--- Yard: " << departed << " of " << trainSize << " departed, " << moves
              << " move(s) ---" << std::endl;
    std::cout << "A:";
    for (int i = 0; i < arrival.size(); ++i)
        std::cout << " " << arrival.get(i);
    std::cout << std::endl;
    for (int s = 1; s <= numSidings; ++s)
    {
        std::cout << "S" << s << ":";
        for (int i = 0; i < sidings[s - 1].size(); ++i)
            std::cout << " " << sidings[s - 1].get(i);
        std::cout << std::endl;
    }
    if (loopCapacity > 0)
    {
        std::cout << "L:";
        for (int i = 0; i < loop.size(); ++i)
            std::cout << " " << loop.get(i);
        std::cout << std::endl;
    }
}
