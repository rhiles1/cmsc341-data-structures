/**
 * CMSC 341 - Spring 2021
 * Project 2 - Binary Trees
 * UserTree.h
 * Implementation for the UTree class.
 */

#include "utree.h"

/**
 * Destructor, deletes all dynamic memory.
 */
UTree::~UTree() {
    clear();
    _root = nullptr;
}

/**
 * Sources a .csv file to populate Account objects and insert them into the UTree.
 * @param infile path to .csv file containing database of accounts
 * @param append true to append to an existing tree structure or false to clear before importing
 */
void UTree::loadData(string infile, bool append) {
    std::ifstream instream(infile);
    string line;
    char delim = ',';
    const int numFields = 5;
    string fields[numFields];

    /* Check to make sure the file was opened */
    if (!instream.is_open()) {
        std::cerr << __FUNCTION__ << ": File " << infile << " could not be opened or located" << endl;
        exit(-1);
    }

    /* Should we append or clear? */
    if (!append) this->clear();

    /* Read in the data from the .csv file and insert into the UTree */
    while (std::getline(instream, line)) {
        std::stringstream buffer(line);

        /* Quick check to make sure each line is formatted correctly */
        int delimCount = 0;
        for (unsigned int c = 0; c < buffer.str().length(); c++) if (buffer.str()[c] == delim) delimCount++;
        if (delimCount != numFields - 1) {
            throw std::invalid_argument(
                    "Malformed input file detected - ensure each line contains 5 fields deliminated by a ','");
        }

        /* Populate the account attributes - 
         * Each line always has 5 sections of data */
        for (int i = 0; i < numFields; i++) {
            std::getline(buffer, line, delim);
            fields[i] = line;
        }
        Account newAcct = Account(fields[0], std::stoi(fields[1]), std::stoi(fields[2]), fields[3], fields[4]);
        this->insert(newAcct);
    }
}

/**
 * Dynamically allocates a new UNode in the tree and passes insertion into DTree. 
 * Should also update heights and detect imbalances in the traversal path after
 * an insertion.
 * @param newAcct Account object to be inserted into the corresponding DTree
 * @return true if the account was inserted, false otherwise
 */
bool UTree::insert(Account newAcct) {
    try {
        _root = insertHelper(_root, newAcct);
        return true;
    } catch (std::runtime_error e) { // disc. already exists
        cout << e.what() << endl;
        return false;
    }
}

UNode *UTree::insertHelper(UNode *currNode, Account newAccount) { // recursive helper fnc. to insert
    if (currNode == nullptr) { // UNode DNE case
        UNode *returnNode = new UNode();
        returnNode->_dtree->insert(newAccount);
        return returnNode;
    }

    if (newAccount.getUsername() < currNode->getUsername()) { // left case
        currNode->_left = insertHelper(currNode->_left, newAccount);
    } else if (newAccount.getUsername() > currNode->getUsername()) { // right case
        currNode->_right = insertHelper(currNode->_right, newAccount);
    } else { // UNode already exists case
        currNode->_dtree->insert(newAccount);
    }

    updateHeight(_root);

    if (abs(checkImbalance(currNode)) > 1)
        return rebalance(currNode);

    return currNode;
}

/**
 * Removes a user with a matching username and discriminator.
 * @param username username to match
 * @param disc discriminator to match
 * @param removed DNode object to hold removed account
 * @return true if an account was removed, false otherwise
 */
bool UTree::removeUser(string username, int disc, DNode *&removed) {
    DNode *userToRemove = retrieveUser(username, disc);
    UNode *uNodeThatHasUser = retrieve(username);
    bool removeValue = uNodeThatHasUser->_dtree->remove(disc, userToRemove);

    // TODO: consider implementing a recursive fnc. to do this
    // https://www.cs.usfca.edu/~galles/visualization/AVLtree.html
    if (uNodeThatHasUser->_dtree->getNumUsers() == 0) { // delete UNode when empty
        if (uNodeThatHasUser->_left != nullptr) {
            UNode *nodeX = uNodeThatHasUser->_left;
            UNode *nodeXBefore = uNodeThatHasUser->_left;
            while (nodeX->_right != nullptr) {
                nodeXBefore = nodeX;
                nodeX = nodeX->_right;
            }
            UNode *nodeXLeft = nodeX->_left;
            nodeXBefore->_right = nodeXLeft;

            uNodeThatHasUser->_dtree = nodeX->_dtree;
            delete nodeX;
            // TODO: check balances up tree
        }
    }
    return removeValue;
}

/**
 * Retrieves a set of users within a UNode.
 * @param username username to match
 * @return UNode with a matching username, nullptr otherwise
 */
UNode *UTree::retrieve(string username) {
    return retrieveHelper(_root, username);
}

UNode *UTree::retrieveHelper(UNode *currNode, string username) { // recursive helper fnc. to retrieve
    if (currNode == nullptr)
        return nullptr;

    if (username < currNode->getUsername()) // left case
        return retrieveHelper(currNode->_left, username);
    else if (username > currNode->getUsername()) // right case
        return retrieveHelper(currNode->_right, username);
    else
        return currNode;
}

/**
 * Retrieves the specified Account within a DNode.
 * @param username username to match
 * @param disc discriminator to match
 * @return DNode with a matching username and discriminator, nullptr otherwise
 */
DNode *UTree::retrieveUser(string username, int disc) {
    return retrieve(username)->_dtree->retrieve(disc);
}

/**
 * Returns the number of users with a specific username.
 * @param username username to match
 * @return number of users with the specified username
 */
int UTree::numUsers(string username) {
    return retrieve(username)->_dtree->getNumUsers();
}

/**
 * Helper for the destructor to clear dynamic memory.
 */
void UTree::clear() {
    clearHelper(_root);
}

void UTree::clearHelper(UNode *currNode) { // recursive helper fnc. to clear
    if (currNode == nullptr) {
        return;
    }
    clearHelper(currNode->_left);
    clearHelper(currNode->_right);

    delete currNode;
}

/**
 * Prints all accounts' details within every DTree.
 */
void UTree::printUsers() const {
    printUsersHelper(_root);
}

void UTree::printUsersHelper(UNode *currNode) const { // recursive helper fnc. to printUsers
    if (currNode == nullptr)
        return;

    printUsersHelper(currNode->_left);

    currNode->_dtree->printAccounts();

    printUsersHelper(currNode->_right);
}

/**
 * Dumps the UTree in the '()' notation.
 */
void UTree::dump(UNode *node) const {
    if (node == nullptr) return;
    cout << "(";
    dump(node->_left);
    cout << node->getUsername() << ":" << node->getHeight() << ":" << node->getDTree()->getNumUsers();
    dump(node->_right);
    cout << ")";
}

/**
 * Updates the height of the specified node.
 * @param node UNode object in which the height will be updated
 */
void UTree::updateHeight(UNode *node) { // updates height recursively
    if (node == nullptr) {
        return;
    }

    if (node->_left != nullptr)
        updateHeight(node->_left);
    if (node->_right != nullptr)
        updateHeight(node->_right);

    int nodeLeftHeight = 0;
    int nodeRightHeight = 0;
    int nodeCurrHeight = 0;

    if (node->_left != nullptr)
        nodeLeftHeight = node->_left->_height;

    if (node->_right != nullptr)
        nodeRightHeight = node->_right->_height;

    if (nodeLeftHeight > nodeRightHeight)
        nodeCurrHeight = nodeLeftHeight + 1;
    else
        nodeCurrHeight = nodeRightHeight + 1;

    node->_height = nodeCurrHeight;
}

/**
 * Checks for an imbalance, defined by AVL rules, at the specified node.
 * @param node UNode object to inspect for an imbalance
 * @return (can change) returns true if an imbalance occured, false otherwise
 */
int UTree::checkImbalance(UNode *node) {
    int nodeLeftHeight = 0;
    int nodeRightHeight = 0;

    if (node->_left != nullptr)
        nodeLeftHeight = node->_left->_height;

    if (node->_right != nullptr)
        nodeRightHeight = node->_right->_height;

    return nodeLeftHeight - nodeRightHeight; // returns height difference of child nodes
}

/**
 * Begins and manages the rebalance procedure for an AVL tree (returns a pointer).
 * @param node UNode object where an imbalance occurred
 * @return UNode object replacing the unbalanced node's position in the tree
 */
UNode *UTree::rebalance(UNode *node) {
    int balance = checkImbalance(node);

    UNode *aNodeRRValue = nullptr;
    UNode *aNodeLLValue = nullptr;
    UNode *aNodeRLValue = nullptr;
    UNode *aNodeLRValue = nullptr;

    if (node->_right != nullptr) { // calculate points in null-friendly way
        if (node->_right->_right != nullptr)
            aNodeRRValue = node->_right->_right;
    }
    if (node->_left != nullptr) {
        if (node->_left->_left != nullptr)
            aNodeLLValue = node->_left->_left;
    }
    if (node->_right != nullptr) {
        if (node->_right->_left != nullptr)
            aNodeRLValue = node->_right->_left;
    }
    if (node->_left != nullptr) {
        if (node->_left->_right != nullptr)
            aNodeLRValue = node->_left->_right;
    }

    // identify which rotation to use
    if (balance < -1 && aNodeRRValue != nullptr) { // right right case
        return leftRotation(node);
    }

    if (balance > 1 && aNodeLLValue != nullptr) { // left left case
        return rightRotation(node);
    }

    if (balance < -1 && aNodeRLValue != nullptr) { // right left case
        node->_right = rightRotation(node->_right);
        return leftRotation(node);
    }

    if (balance > 1 && aNodeLRValue != nullptr) { // left right case
        node->_left = leftRotation(node->_left);
        return rightRotation(node);
    }
}

UNode *UTree::leftRotation(UNode *currNode) {
    UNode *grandParent = currNode;
    UNode *parent = currNode->_right;
    UNode *child = currNode->_right->_right;

    UNode *childZero = grandParent->_left; // stays same
    UNode *childOne = parent->_left;
    if (child != nullptr) {
        UNode *childTwo = child->_left; // stays same
        UNode *childThree = child->_right; // stays same
    }

    parent->_left = grandParent;

    grandParent->_right = childOne;

    grandParent->_height = 1;
    parent->_height = 2;
    if (child != nullptr)
        child->_height = 1;

    return parent;
}

UNode *UTree::rightRotation(UNode *currNode) {
    UNode *grandParent = currNode;
    UNode *parent = currNode->_left;
    UNode *child = currNode->_left->_left;

    if (child != nullptr) {
        UNode *childZero = child->_left; // stays same
        UNode *childOne = child->_right; // stays same
    }
    UNode *childTwo = parent->_right;
    UNode *childThree = grandParent->_right; // stays same

    parent->_right = grandParent;

    grandParent->_left = childTwo;

    grandParent->_height = 1;
    parent->_height = 2;
    if (child != nullptr)
        child->_height = 1;

    return parent;
}
