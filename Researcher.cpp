#include "Researcher.h"

Researcher::Researcher()
    : fullName(""),
      capacity(0),
      assignedArtifacts(nullptr),
      numAssigned(0)
{
}

Researcher::Researcher(const std::string &name, int cap)
    : fullName(name),
      capacity(cap),
      assignedArtifacts(nullptr),
      numAssigned(0)
{
    if (capacity > 0)
    {
        assignedArtifacts = new int[capacity];
    }
}

Researcher::~Researcher()
{
    delete[] assignedArtifacts;
    assignedArtifacts = nullptr;
}

bool Researcher::addArtifact(int artifactID)
{
    // Check if artifact is already assigned to this researcher
    if (hasArtifact(artifactID))
        return false;

    // Check capacity constraint
    if (numAssigned >= capacity)
        return false;

    // Add artifact ID to assignment list
    assignedArtifacts[numAssigned] = artifactID;
    numAssigned++;

    return true;
}

bool Researcher::removeArtifact(int artifactID)
{
    // Search for artifact ID in assignment list
    int index = -1;
    for (int i = 0; i < numAssigned; i++)
    {
        if (assignedArtifacts[i] == artifactID)
        {
            index = i;
            break;
        }
    }

    // If artifact not found, return false
    if (index == -1)
        return false;

    // Shift remaining elements to fill the gap
    for (int i = index; i < numAssigned - 1; i++)
    {
        assignedArtifacts[i] = assignedArtifacts[i + 1];
    }

    numAssigned--;
    return true;
}

void Researcher::removeAllArtifacts()
{
    // Reset assignment count (controller handles AVL updates)
    numAssigned = 0;
}

bool Researcher::hasArtifact(int artifactID) const
{
    // Check if artifactID exists in assignedArtifacts array
    for (int i = 0; i < numAssigned; i++)
    {
        if (assignedArtifacts[i] == artifactID)
            return true;
    }
    return false;
}
Researcher::Researcher(const Researcher& other)
    : fullName(other.fullName),
      capacity(other.capacity),
      assignedArtifacts(nullptr),
      numAssigned(other.numAssigned)
{
    if (capacity > 0)
    {
        assignedArtifacts = new int[capacity];
        for (int i = 0; i < numAssigned; i++)
        {
            assignedArtifacts[i] = other.assignedArtifacts[i];
        }
    }
}

Researcher& Researcher::operator=(const Researcher& other)
{
    if (this == &other)
        return *this;

    delete[] assignedArtifacts;

    fullName = other.fullName;
    capacity = other.capacity;
    numAssigned = other.numAssigned;
    assignedArtifacts = nullptr;

    if (capacity > 0)
    {
        assignedArtifacts = new int[capacity];
        for (int i = 0; i < numAssigned; i++)
        {
            assignedArtifacts[i] = other.assignedArtifacts[i];
        }
    }

    return *this;
}
