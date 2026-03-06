#include "Artifact.h"

Artifact::Artifact()
    : artifactID(-1),
      name(""),
      rarityLevel(1),
      researchValue(0),
      assignedToName(""),
      usageCount(0)   // initially, artifact has never been assigned
{
}

Artifact::Artifact(int id, const std::string &n, int rarity, int value)
    : artifactID(id),
      name(n),
      rarityLevel(rarity),
      researchValue(value),
      assignedToName(""),
      usageCount(0)   // assignment count starts from zero
{
}

void Artifact::updateValueBasedOnUsage()
{
    // Increase the number of successful assignments
    usageCount++;

    // Update research value according to assignment rule:
    // researchValue += rarityLevel * usageCount
    researchValue += rarityLevel * usageCount;
}
