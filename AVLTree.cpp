#include "AVLTree.h"

AVLTree::AVLTree()
    : root(nullptr)
{
}

AVLTree::~AVLTree()
{
    clear();
}

void AVLTree::clear()
{
    clear(root);
    root = nullptr;
}

void AVLTree::clear(ArtifactNode *node)
{
    // Post-order delete to free all nodes safely
    if (!node) return;

    clear(node->left);
    clear(node->right);
    delete node;
}

ArtifactNode *AVLTree::rotateLeft(ArtifactNode *x)
{
    // Standard AVL left rotation
    ArtifactNode *y = x->right;
    ArtifactNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(height(x->left), height(x->right)) + 1;
    y->height = std::max(height(y->left), height(y->right)) + 1;

    return y;
}

ArtifactNode *AVLTree::rotateRight(ArtifactNode *y)
{
    // Standard AVL right rotation
    ArtifactNode *x = y->left;
    ArtifactNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(height(y->left), height(y->right)) + 1;
    x->height = std::max(height(x->left), height(x->right)) + 1;

    return x;
}

ArtifactNode *AVLTree::findMinNode(ArtifactNode *node) const
{
    // Return leftmost node in subtree
    ArtifactNode *current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

ArtifactNode *AVLTree::insert(ArtifactNode *node, const Artifact &artifact, bool &inserted)
{
    // Standard BST insert by artifactID with AVL rebalancing
    if (!node)
    {
        inserted = true;
        return new ArtifactNode(artifact);
    }

    if (artifact.artifactID < node->data.artifactID)
        node->left = insert(node->left, artifact, inserted);
    else if (artifact.artifactID > node->data.artifactID)
        node->right = insert(node->right, artifact, inserted);
    else
    {
        inserted = false;
        return node;
    }

    node->height = 1 + std::max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && artifact.artifactID < node->left->data.artifactID)
        return rotateRight(node);

    if (balance < -1 && artifact.artifactID > node->right->data.artifactID)
        return rotateLeft(node);

    if (balance > 1 && artifact.artifactID > node->left->data.artifactID)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && artifact.artifactID < node->right->data.artifactID)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

ArtifactNode *AVLTree::remove(ArtifactNode *node, int artifactID, bool &removed)
{
    // Standard BST deletion with AVL rebalancing
    if (!node) return nullptr;

    if (artifactID < node->data.artifactID)
        node->left = remove(node->left, artifactID, removed);
    else if (artifactID > node->data.artifactID)
        node->right = remove(node->right, artifactID, removed);
    else
    {
        removed = true;

        if (!node->left || !node->right)
        {
            ArtifactNode *temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        }

        ArtifactNode *temp = findMinNode(node->right);
        node->data = temp->data;
        node->right = remove(node->right, temp->data.artifactID, removed);
    }

    node->height = 1 + std::max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    if (balance > 1 && getBalance(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

ArtifactNode *AVLTree::find(ArtifactNode *node, int artifactID) const
{
    // Recursive BST search by artifactID
    if (!node) return nullptr;

    if (artifactID == node->data.artifactID)
        return node;
    if (artifactID < node->data.artifactID)
        return find(node->left, artifactID);

    return find(node->right, artifactID);
}

void AVLTree::setAssignedTo(int artifactID, const std::string &researcherName)
{
    // Assign artifact to given researcher name
    ArtifactNode *node = findArtifact(artifactID);
    if (node)
        node->data.assignedToName = researcherName;
}

void AVLTree::clearAssignedTo(int artifactID)
{
    // Clear assignment information for artifact
    ArtifactNode *node = findArtifact(artifactID);
    if (node)
        node->data.assignedToName = "";
}

void AVLTree::printUnassigned(ArtifactNode *node) const
{
    // Inorder traversal printing only unassigned artifacts
    if (!node) return;

    printUnassigned(node->left);

    if (node->data.assignedToName.empty())
    {
        std::cout << node->data.artifactID << " "
                  << node->data.name << " "
                  << node->data.rarityLevel << " "
                  << node->data.researchValue << std::endl;
    }

    printUnassigned(node->right);
}

int AVLTree::getArtifactCount(ArtifactNode *node) const
{
    // Return total number of nodes in subtree
    if (!node) return 0;
    return 1 + getArtifactCount(node->left) + getArtifactCount(node->right);
}

int AVLTree::getTotalRarity(ArtifactNode *node) const
{
    // Sum rarityLevel values in subtree
    if (!node) return 0;
    return node->data.rarityLevel +
           getTotalRarity(node->left) +
           getTotalRarity(node->right);
}

void AVLTree::traversePostOrderForStats(ArtifactNode *node) const
{
    // Post-order traversal for statistics output
    if (!node) return;

    traversePostOrderForStats(node->left);
    traversePostOrderForStats(node->right);

    std::cout << node->data.artifactID << " "
              << node->data.name << " "
              << node->data.rarityLevel << " "
              << node->data.researchValue << " ";

    if (node->data.assignedToName.empty())
        std::cout << "UNASSIGNED";
    else
        std::cout << node->data.assignedToName;

    std::cout << std::endl;
}


int AVLTree::height(ArtifactNode *node) const
{
    return node ? node->height : -1;
}

int AVLTree::getBalance(ArtifactNode *node) const
{
    if (!node) return 0;
    return height(node->left) - height(node->right);
}

ArtifactNode *AVLTree::findArtifact(int artifactID) const
{
    return find(root, artifactID);
}
bool AVLTree::insertArtifact(const Artifact &artifact)
{
    bool inserted = false;
    root = insert(root, artifact, inserted);
    return inserted;
}

bool AVLTree::removeArtifact(int artifactID)
{
    bool removed = false;
    root = remove(root, artifactID, removed);
    return removed;
}

void AVLTree::printUnassigned() const
{
    printUnassigned(root);
}

int AVLTree::getArtifactCount() const
{
    return getArtifactCount(root);
}

int AVLTree::getTotalRarity() const
{
    return getTotalRarity(root);
}

void AVLTree::traversePostOrderForStats() const
{
    traversePostOrderForStats(root);
}
void AVLTree::printMatchRarity(ArtifactNode *node, int minRarity) const
{
    if (!node) return;

    printMatchRarity(node->left, minRarity);

    if (node->data.rarityLevel >= minRarity)
    {
        std::cout << node->data.artifactID << " "
                  << node->data.name << " "
                  << node->data.rarityLevel << " "
                  << node->data.researchValue << " ";

        if (node->data.assignedToName.empty())
            std::cout << "UNASSIGNED";
        else
            std::cout << "ASSIGNED:" << node->data.assignedToName;

        std::cout << std::endl;
    }

    printMatchRarity(node->right, minRarity);
}

void AVLTree::printMatchRarity(int minRarity) const
{
    printMatchRarity(root, minRarity);
}
