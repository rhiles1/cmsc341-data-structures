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
    clear(_root);
    _root = nullptr;
}

/**
 * Overloaded assignment operator, makes a deep copy of a DTree.
 * @param rhs Source DTree to copy
 * @return Deep copy of rhs
 */
DTree &DTree::operator=(const DTree &rhs) {
    if (this != &rhs) {
        clear(_root);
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
    if (currNode == nullptr)
        return new DNode(newAccount);
    else if (currNode->_vacant) { // vacant case
        if (retrieve(newAccount._disc) == nullptr) {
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

    updateNumVacant(_root);
    updateSize(_root);

    // check balance
    if (checkImbalance(currNode))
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
    if (removed == nullptr)
        return false;

    if (disc == removed->_account._disc) {
        removed->_vacant = true;
        removed->_numVacant++;
        updateNumVacant(_root);
        updateSize(_root);
        return true;
    } else if (disc > removed->_account._disc) { // right case
        return remove(disc, removed->_right);
    } else {
        return remove(disc, removed->_left);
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
    if (currNode == nullptr)
        return nullptr;
    if (currNode->_account._disc == disc && !currNode->_vacant) {
        return currNode;
    } else if (disc > currNode->_account._disc) { // right case
        return retrieveHelper(disc, currNode->_right);
    } else {
        return retrieveHelper(disc, currNode->_left);
    }
}

/**
 * Helper for the destructor to clear dynamic memory.
 */
void DTree::clear(DNode *currNode) {
    if (currNode == nullptr) {
        return;
    }
    clear(currNode->_left);
    clear(currNode->_right);

    delete currNode;
}

/**
 * Prints all accounts' details within the DTree.
 */
void DTree::printAccounts() const {
    printAccountsHelper(_root);
}

void DTree::printAccountsHelper(DNode *currNode) const {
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

//----------------
/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (pass by reference).
 * @param node DNode root of the subtree to balance
 */

/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (returns a pointer).
 * @param node DNode root of the subtree to balance
 * @return DNode root of the balanced subtree
 */
DNode *DTree::rebalance(DNode *node) {
    int i = 0;
    // step one: convert subtree into array
    DNode **nodeArray = new DNode *[node->_size];
    populateArray(node, nodeArray, 0);
    _root = nullptr;

    // step two: insert into tree & update size and vacancy
    DNode *returnNode = rebalanceReInsert(0, node->_size - 1, nodeArray);
    updateNumVacant(returnNode);
    updateSize(returnNode);

    // step three: return new root
    delete[] nodeArray;
    return returnNode;
}

int DTree::populateArray(DNode *currNode, DNode **nodeArray, int currIndex) {
    DNode *nodeToDelete = nullptr;

    if (currNode->_left != nullptr)
        currIndex = populateArray(currNode->_left, nodeArray, currIndex);
    if (!currNode->_vacant)
        nodeArray[currIndex++] = currNode;
    else
        nodeToDelete = currNode;
    if (currNode->_right != nullptr)
        currIndex = populateArray(currNode->_right, nodeArray, currIndex);
    currNode->_left = nullptr;
    currNode->_right = nullptr;

    if (nodeToDelete != nullptr)
        delete nodeToDelete;

    return currIndex;
}

DNode *DTree::rebalanceReInsert(int lower, int upper, DNode **array) {
    if (lower > upper) { // base case
        return nullptr;
    }

    int middle = (lower + upper) / 2;
    DNode *currNode = array[middle];

    currNode->_left = rebalanceReInsert(lower, middle - 1, array);

    currNode->_right = rebalanceReInsert(middle + 1, upper, array);

    return currNode;
}

void DTree::assignmentOperatorHelper(DNode *&currNodeLHS, DNode *currNodeRHS) {
    if (currNodeRHS == nullptr)
        currNodeLHS = nullptr;
    else {
        currNodeLHS = new DNode(currNodeRHS->_account);
        currNodeLHS->_numVacant = currNodeRHS->_numVacant;
        currNodeLHS->_size = currNodeRHS->_size;
        currNodeLHS->_vacant = currNodeRHS->_vacant;

        assignmentOperatorHelper(currNodeLHS->_left, currNodeRHS->_left);
        assignmentOperatorHelper(currNodeLHS->_right, currNodeRHS->_right);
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