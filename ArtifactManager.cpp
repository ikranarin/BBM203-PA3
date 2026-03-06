#include "ArtifactManager.h"
#include <iostream>
#include <sstream>

ArtifactManager::ArtifactManager()
{
}

ArtifactManager::~ArtifactManager()
{
}

int ArtifactManager::tokenize(const std::string &line, std::string tokens[], int maxTokens) const
{
    std::istringstream iss(line);
    std::string tok;
    int count = 0;
    while (iss >> tok && count < maxTokens)
    {
        tokens[count++] = tok;
    }
    return count;
}

void ArtifactManager::parseAndExecute(const std::string &line)
{
    // Tokenize input line and dispatch command
    std::string tokens[10];
    int count = tokenize(line, tokens, 10);
    if (count == 0) return;

    const std::string &cmd = tokens[0];

    if (cmd == "ADD_ARTIFACT")
        handleAddArtifact(tokens, count);
    else if (cmd == "REMOVE_ARTIFACT")
        handleRemoveArtifact(tokens, count);
    else if (cmd == "HIRE_RESEARCHER")
        handleHireResearcher(tokens, count);
    else if (cmd == "FIRE_RESEARCHER")
        handleFireResearcher(tokens, count);
    else if (cmd == "REQUEST")
        handleRequest(tokens, count);
    else if (cmd == "RETURN")
        handleReturn(tokens, count);
    else if (cmd == "RETURN_ALL")
        handleReturnAll(tokens, count);
    else if (cmd == "RESEARCHER_LOAD")
        handleResearcherLoad(tokens, count);
    else if (cmd == "MATCH_RARITY")
        handleMatchRarity(tokens, count);
    else if (cmd == "PRINT_UNASSIGNED")
        handlePrintUnassigned(tokens, count);
    else if (cmd == "PRINT_STATS")
        handlePrintStats(tokens, count);
    else if (cmd == "CLEAR")
        handleClear(tokens, count);
    else
        std::cout << "Error: Unknown command '" << cmd << "'." << std::endl;
}

// =================== COMMAND HANDLERS ===================

void ArtifactManager::handleAddArtifact(const std::string tokens[], int count)
{
    // Validate parameter count and insert artifact
    if (count != 5) return;

    int id = std::stoi(tokens[1]);
    std::string name = tokens[2];
    int rarity = std::stoi(tokens[3]);
    int value = std::stoi(tokens[4]);

    Artifact a(id, name, rarity, value);
    if (artifactTree.insertArtifact(a))
        std::cout << "Artifact " << id << " added." << std::endl;
    else
        std::cout << "Error: Artifact " << id << " already exists." << std::endl;
}

void ArtifactManager::handleRemoveArtifact(const std::string tokens[], int count)
{
    // Remove artifact and update researcher if assigned
    if (count != 2) return;

    int id = std::stoi(tokens[1]);
    ArtifactNode *node = artifactTree.findArtifact(id);
    if (!node)
    {
        std::cout << "Error: Artifact " << id << " not found." << std::endl;
        return;
    }

    if (!node->data.assignedToName.empty())
    {
        ResearcherNode *r = researcherTree.findResearcher(node->data.assignedToName);
        if (r)
            r->data.removeArtifact(id);
    }

    artifactTree.removeArtifact(id);
    std::cout << "Artifact " << id << " removed." << std::endl;
}

void ArtifactManager::handleHireResearcher(const std::string tokens[], int count)
{
    // Insert researcher into Red-Black Tree
    if (count != 3) return;

    std::string name = tokens[1];
    int cap = std::stoi(tokens[2]);

    Researcher r(name, cap);
    if (researcherTree.insertResearcher(r))
        std::cout << "Researcher " << name << " hired." << std::endl;
    else
        std::cout << "Error: Researcher " << name << " already exists." << std::endl;
}

void ArtifactManager::handleFireResearcher(const std::string tokens[], int count)
{
    // Remove researcher and unassign all their artifacts
    if (count != 2) return;

    std::string name = tokens[1];
    ResearcherNode *r = researcherTree.findResearcher(name);
    if (!r)
    {
        std::cout << "Error: Researcher " << name << " not found." << std::endl;
        return;
    }

    for (int i = 0; i < r->data.numAssigned; i++)
        artifactTree.clearAssignedTo(r->data.assignedArtifacts[i]);

    researcherTree.removeResearcher(name);
    std::cout << "Researcher " << name << " fired." << std::endl;
}

void ArtifactManager::handleRequest(const std::string tokens[], int count)
{
    // Assign artifact to researcher if all constraints pass
    if (count != 3) return;

    std::string name = tokens[1];
    int id = std::stoi(tokens[2]);

    ResearcherNode *r = researcherTree.findResearcher(name);
    if (!r)
    {
        std::cout << "Error: Researcher " << name << " not found." << std::endl;
        return;
    }

    ArtifactNode *a = artifactTree.findArtifact(id);
    if (!a)
    {
        std::cout << "Error: Artifact " << id << " not found." << std::endl;
        return;
    }

    if (!a->data.assignedToName.empty())
    {
        std::cout << "Error: Artifact " << id << " already assigned." << std::endl;
        return;
    }

    if (!r->data.addArtifact(id))
    {
        std::cout << "Error: Researcher " << name << " is at full capacity." << std::endl;
        return;
    }

    a->data.assignedToName = name;
    a->data.updateValueBasedOnUsage();

    std::cout << "Artifact " << id << " assigned to " << name << "." << std::endl;
}

void ArtifactManager::handleReturn(const std::string tokens[], int count)
{
    // Return single artifact from researcher
    if (count != 3) return;

    std::string name = tokens[1];
    int id = std::stoi(tokens[2]);

    ResearcherNode *r = researcherTree.findResearcher(name);
    ArtifactNode *a = artifactTree.findArtifact(id);

    if (!r || !a)
    {
        std::cout << "Error: Invalid RETURN request." << std::endl;
        return;
    }

    if (a->data.assignedToName != name)
    {
        std::cout << "Error: Artifact " << id << " is not assigned to " << name << "." << std::endl;
        return;
    }

    r->data.removeArtifact(id);
    artifactTree.clearAssignedTo(id);

    std::cout << "Artifact " << id << " returned by " << name << "." << std::endl;
}

void ArtifactManager::handleReturnAll(const std::string tokens[], int count)
{
    // Return all artifacts supervised by researcher
    if (count != 2) return;

    std::string name = tokens[1];
    ResearcherNode *r = researcherTree.findResearcher(name);
    if (!r)
    {
        std::cout << "Error: Researcher " << name << " not found." << std::endl;
        return;
    }

    for (int i = 0; i < r->data.numAssigned; i++)
        artifactTree.clearAssignedTo(r->data.assignedArtifacts[i]);

    r->data.removeAllArtifacts();
    std::cout << "All artifacts returned by " << name << "." << std::endl;
}

void ArtifactManager::handleResearcherLoad(const std::string tokens[], int count)
{
    // Print number of artifacts supervised by researcher
    if (count != 2) return;

    std::string name = tokens[1];
    ResearcherNode *r = researcherTree.findResearcher(name);
    if (!r)
    {
        std::cout << "Error: Researcher " << name << " not found." << std::endl;
        return;
    }

    std::cout << name << " supervises " << r->data.numAssigned << " artifacts." << std::endl;
}

void ArtifactManager::handleMatchRarity(const std::string tokens[], int count)
{
    // Print artifacts with rarity >= given threshold
    if (count != 2) return;

    int minRarity = std::stoi(tokens[1]);
    std::cout << "=== MATCH_RARITY " << minRarity << " ===" << std::endl;

    artifactTree.printMatchRarity(minRarity);

}

void ArtifactManager::handlePrintUnassigned(const std::string tokens[], int count)
{
    // Print all unassigned artifacts
    std::cout << "Unassigned artifacts:" << std::endl;
    artifactTree.printUnassigned();
}

void ArtifactManager::handlePrintStats(const std::string tokens[], int count)
{
    // Compute and print system statistics
    int totalArtifacts = artifactTree.getArtifactCount();
    int totalResearchers = researcherTree.getResearcherCount();

    int avgRarity = (totalArtifacts == 0) ? 0 :
        artifactTree.getTotalRarity() / totalArtifacts;

    int avgLoad = (totalResearchers == 0) ? 0 :
        researcherTree.getTotalLoad() / totalResearchers;

    std::cout << "=== SYSTEM STATISTICS ===" << std::endl;
    std::cout << "Artifacts: " << totalArtifacts << std::endl;
    std::cout << "Researchers: " << totalResearchers << std::endl;
    std::cout << "Average rarity: " << avgRarity << std::endl;
    std::cout << "Average load: " << avgLoad << std::endl;

    std::cout << "Researchers:" << std::endl;
    researcherTree.traversePreOrderForStats();

    std::cout << "Artifacts:" << std::endl;
    artifactTree.traversePostOrderForStats();
}

void ArtifactManager::handleClear(const std::string tokens[], int count)
{
    // Clear both trees and reset system
    artifactTree.clear();
    researcherTree.clear();
    std::cout << "All data cleared." << std::endl;
}
