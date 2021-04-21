/**
 * CMSC 341 - Spring 2021
 * Project 2 - Binary Trees
 * DiscriminatorTree.cpp
 * Implementation for the DTree class.
 */

#include "dtree.h"

/**
 * Destructor, deletes all dynamic memory.
 */
DTree::~DTree() {
    clear();
    _root = nullptr;
}

/**
 * Overloaded assignment operator, makes a deep copy of a DTree.
 * @param rhs Source DTree to copy
 * @return Deep copy of rhs
 */
DTree &DTree::operator=(const DTree &rhs) {
    if (this != &rhs) {
        clear();
        assignmentOperatorHelper(_root, rhs._root);
    }
    return *this;
}

/**
 * Dynamically allocates a new DNode in the tree.
 * Should also update heights and detect imbalances in the traversal path
 * an insertion.
 * @param newAcct Account object to be contained within the new DNode
 * @return true if the account was inserted, false otherwise
 */
bool DTree::insert(Account newAcct) {
    try {
        _root = insertHelper(_root, newAcct);
        return true;
    } catch (std::exception e) {
        return false;
    }
}

DNode *DTree::insertHelper(DNode *currNode, Account newAccount) {
    if (currNode == nullptr) // new DNode case
        return new DNode(newAccount);
    else if (currNode->_vacant) { // vacant case
        if (retrieve(newAccount._disc) == nullptr) { // null checking
            if (currNode->_left != nullptr && currNode->_right != nullptr) {
                if (newAccount._disc > currNode->_left->_account._disc &&
                    newAccount._disc < currNode->_right->_account._disc) {
                    currNode->_account = newAccount;
                    currNode->_vacant = false;
                }
            } else if (currNode->_left != nullptr) {
                if (newAccount._disc > currNode->_left->_account._disc) {
                    currNode->_account = newAccount;
                    currNode->_vacant = false;
                }
            } else if (currNode->_right != nullptr) {
                if (newAccount._disc < currNode->_right->_account._disc) {
                    currNode->_account = newAccount;
                    currNode->_vacant = false;
                }
            } else {
                currNode->_account = newAccount;
                currNode->_vacant = false;
            }
        }
    }

    if (newAccount._disc < currNode->_account._disc) // left case
        currNode->_left = insertHelper(currNode->_left, newAccount);
    else if (newAccount._disc > currNode->_account._disc) // left case
        currNode->_right = insertHelper(currNode->_right, newAccount);
    else // already exists case && terminates
        throw std::overflow_error("Account already exists! ");

    updateNumVacant(_root); // updated vacancy & size
    updateSize(_root);

    if (checkImbalance(currNode)) // check balance
        return rebalance(currNode);

    return currNode;
}

/**
 * Removes the specified DNode from the tree.
 * @param disc discriminator to match
 * @param removed DNode object to hold removed account
 * @return true if an account was removed, false otherwise
 */
bool DTree::remove(int disc, DNode *&removed) {
    if (removed == nullptr) // node not found case
        return false;

    if (disc == removed->_account._disc) { // node found case
        removed->_vacant = true;
        removed->_numVacant++;
        updateNumVacant(_root);
        updateSize(_root);
        return true;
    } else if (disc > removed->_account._disc) { // right case
        return remove(disc, removed->_right);
    } else {
        return remove(disc, removed->_left); // left case
    }
}

/**
 * Retrieves the specified Account within a DNode.
 * @param disc discriminator int to search for
 * @return DNode with a matching discriminator, nullptr otherwise
 */
DNode *DTree::retrieve(int disc) {
    if (_root != nullptr) {
        return retrieveHelper(disc, _root);
    }
    return nullptr;
}

DNode *DTree::retrieveHelper(int disc, DNode *currNode) {
    if (currNode == nullptr) // node not found case
        return nullptr;
    if (currNode->_account._disc == disc && !currNode->_vacant) { // node found case
        return currNode;
    } else if (disc > currNode->_account._disc) { // right case
        return retrieveHelper(disc, currNode->_right);
    } else {
        return retrieveHelper(disc, currNode->_left); // left case
    }
}

/**
 * Helper for the destructor to clear dynamic memory.
 */
void DTree::clear() {
    clearHelper(_root);
}

void DTree::clearHelper(DNode *currNode) { // recursive helper fnc. to clear
    if (currNode == nullptr) {
        return;
    }
    clearHelper(currNode->_left); // left case
    clearHelper(currNode->_right); // right case

    delete currNode; // deallocates memory
}

/**
 * Prints all accounts' details within the DTree.
 */
void DTree::printAccounts() const {
    printAccountsHelper(_root);
}

void DTree::printAccountsHelper(DNode *currNode) const { // recursive helper function to printAccounts
    if (currNode == nullptr)
        return;

    printAccountsHelper(currNode->_left);

    cout << currNode->_account << endl;

    printAccountsHelper(currNode->_right);
}

/**
 * Dump the DTree in the '()' notation.
 */
void DTree::dump(DNode *node) const {
    if (node == nullptr) return;
    cout << "(";
    dump(node->_left);
    cout << node->getAccount().getDiscriminator() << ":" << node->getSize() << ":" << node->getNumVacant();
    dump(node->_right);
    cout << ")";
}

/**
 * Returns the number of valid users in the tree.
 * @return number of non-vacant nodes
 */
int DTree::getNumUsers() const {
    return _root->_size;
}

/**
 * Updates the size of a node based on the imedaite children's sizes
 * @param node DNode object in which the size will be updated
 */
void DTree::updateSize(DNode *node) {
    if (node == nullptr) {
        return;
    }

    updateSize(node->_left);
    updateSize(node->_right);

    int nodeLeftSize = 0;
    int nodeRightSize = 0;
    int nodeCurrSize = 0;
    if (!node->_vacant)
        nodeCurrSize++;

    if (node->_left != nullptr)
        nodeLeftSize = node->_left->_size;

    if (node->_right != nullptr)
        nodeRightSize = node->_right->_size;

    node->_size = nodeLeftSize + nodeRightSize + nodeCurrSize;
}

/**
 * Updates the number of vacant nodes in a node's subtree based on the immediate children
 * @param node DNode object in which the number of vacant nodes in the subtree will be updated
 */
void DTree::updateNumVacant(DNode *node) {
    if (node == nullptr) {
        return;
    }

    updateNumVacant(node->_left);
    updateNumVacant(node->_right);

    int nodeLeftSize = 0;
    int nodeRightSize = 0;
    int nodeCurrSize = 0;
    if (node->_vacant)
        nodeCurrSize++;

    if (node->_left != nullptr)
        nodeLeftSize = node->_left->_numVacant;

    if (node->_right != nullptr)
        nodeRightSize = node->_right->_numVacant;

    node->_numVacant = nodeLeftSize + nodeRightSize + nodeCurrSize;
}

/**
 * Checks for an imbalance, defined by 'Discord' rules, at the specified node.
 * @param checkImbalance DNode object to inspect for an imbalance
 * @return (can change) returns true if an imbalance occured, false otherwise
 */
bool DTree::checkImbalance(DNode *node) {
    int nodeLeftSize = 0;
    int nodeRightSize = 0;

    if (node->_left != nullptr)
        nodeLeftSize = node->_left->_size;

    if (node->_right != nullptr)
        nodeRightSize = node->_right->_size;

    if ((nodeRightSize >= nodeLeftSize * 1.5 || nodeLeftSize >= nodeRightSize * 1.5)
        && (nodeRightSize > 4 || nodeLeftSize > 4)) {
        return true;
    } else {
        return false;
    }
}

/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (returns a pointer).
 * @param node DNode root of the subtree to balance
 * @return DNode root of the balanced subtree
 */
DNode *DTree::rebalance(DNode *node) {
    // step one: convert subtree into array
    DNode **nodeArray = new DNode *[node->_size];
    populateOrderedArray(node, nodeArray, 0);
    _root = nullptr;

    // step two: insert into tree & update size and vacancy
    DNode *returnNode = rebalanceReInsert(0, node->_size - 1, nodeArray);
    updateNumVacant(returnNode);
    updateSize(returnNode);

    // step three: return new root
    delete[] nodeArray;
    return returnNode;
}

int DTree::populateOrderedArray(DNode *currNode, DNode **nodeArray, int currIndex) {
    DNode *nodeToDelete = nullptr; // in case of vacant node => memory deallocated

    if (currNode->_left != nullptr) // left case
        currIndex = populateOrderedArray(currNode->_left, nodeArray, currIndex);
    if (!currNode->_vacant) // non-vacant case
        nodeArray[currIndex++] = currNode;
    else // vacant case
        nodeToDelete = currNode;
    if (currNode->_right != nullptr) // right case
        currIndex = populateOrderedArray(currNode->_right, nodeArray, currIndex);

    currNode->_left = nullptr; // sets child pts. to null
    currNode->_right = nullptr;

    if (nodeToDelete != nullptr) // deallocates memory
        delete nodeToDelete;

    return currIndex; // returns array index
}

DNode *DTree::rebalanceReInsert(int lower, int upper, DNode **array) {
    if (lower > upper) { // base case
        return nullptr;
    }

    int middleNodeIndex = (lower + upper) / 2; // calculates middle node
    DNode *currNode = array[middleNodeIndex];

    currNode->_left = rebalanceReInsert(lower, middleNodeIndex - 1, array); // left case

    currNode->_right = rebalanceReInsert(middleNodeIndex + 1, upper, array);

    return currNode; // returns new root
}

void DTree::assignmentOperatorHelper(DNode *&currNodeLHS, DNode *currNodeRHS) {
    if (currNodeRHS == nullptr) // null case
        currNodeLHS = nullptr;
    else {
        currNodeLHS = new DNode(currNodeRHS->_account); // sets node
        currNodeLHS->_numVacant = currNodeRHS->_numVacant;
        currNodeLHS->_size = currNodeRHS->_size;
        currNodeLHS->_vacant = currNodeRHS->_vacant;

        assignmentOperatorHelper(currNodeLHS->_left, currNodeRHS->_left); // left case
        assignmentOperatorHelper(currNodeLHS->_right, currNodeRHS->_right); // right case
    }
}

/**
 * Overloaded << operator for an Account to print out the account details
 * @param sout ostream object
 * @param acct Account objec to print
 * @return ostream object containing stream of account details
 */
ostream &operator<<(ostream &sout, const Account &acct) {
    sout << "Account name: " << acct.getUsername() <<
         "\n\tDiscriminator: " << acct.getDiscriminator() <<
         "\n\tNitro: " << acct.hasNitro() <<
         "\n\tBadge: " << acct.getBadge() <<
         "\n\tStatus: " << acct.getStatus();
    return sout;
}
