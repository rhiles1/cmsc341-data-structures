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
 // TODO: Destructor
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
    if(!instream.is_open()) {
        std::cerr << __FUNCTION__ << ": File " << infile << " could not be opened or located" << endl;
        exit(-1);
    }

    /* Should we append or clear? */
    if(!append) this->clear();

    /* Read in the data from the .csv file and insert into the UTree */
    while(std::getline(instream, line)) {
        std::stringstream buffer(line);

        /* Quick check to make sure each line is formatted correctly */
        int delimCount = 0;
        for(unsigned int c = 0; c < buffer.str().length(); c++) if(buffer.str()[c] == delim) delimCount++;
        if(delimCount != numFields - 1) {
            throw std::invalid_argument("Malformed input file detected - ensure each line contains 5 fields deliminated by a ','");
        }

        /* Populate the account attributes - 
         * Each line always has 5 sections of data */
        for(int i = 0; i < numFields; i++) {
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
        if (!insertHelper(_root, newAcct)) // non-root case
            return false;
    } catch (std::runtime_error e) { // disc. already exists
        cout << e.what() << endl;
        return false;
    }

    // check balance blah blah blah
    updateHeight(_root);
    checkAndRebalance(_root);
}

bool UTree::insertHelper(UNode *currNode, Account newAcct) {
    if (_root == nullptr) {
        _root = new UNode();
        _root->_dtree->insert(newAcct);
    } else if (newAcct.getUsername() == currNode->getUsername()) { // disc. already exists
        return false;
        // throw std::runtime_error("Discriminator already exists! ");
    } else if (newAcct.getUsername() > currNode->getUsername()){ // right case
        if (currNode->_right == nullptr){
            currNode->_right = new UNode();
            currNode->_right->_dtree->insert(newAcct);
        } else {
            insertHelper(currNode->_right, newAcct);
        }
    } else { // left case
        if (currNode->_left == nullptr){
            currNode->_left = new UNode();
            currNode->_left->_dtree->insert(newAcct);
        } else {
            insertHelper(currNode->_left, newAcct);
        }
    }
    return true;
}

/**
 * Removes a user with a matching username and discriminator.
 * @param username username to match
 * @param disc discriminator to match
 * @param removed DNode object to hold removed account
 * @return true if an account was removed, false otherwise
 */
bool UTree::removeUser(string username, int disc, DNode*& removed) {

}

/**
 * Retrieves a set of users within a UNode.
 * @param username username to match
 * @return UNode with a matching username, nullptr otherwise
 */
UNode* UTree::retrieve(string username) {

}

/**
 * Retrieves the specified Account within a DNode.
 * @param username username to match
 * @param disc discriminator to match
 * @return DNode with a matching username and discriminator, nullptr otherwise
 */
DNode* UTree::retrieveUser(string username, int disc) {

}

/**
 * Returns the number of users with a specific username.
 * @param username username to match
 * @return number of users with the specified username
 */
int UTree::numUsers(string username) {

}

/**
 * Helper for the destructor to clear dynamic memory.
 */
void UTree::clear() {
    
}

/**
 * Prints all accounts' details within every DTree.
 */
void UTree::printUsers() const {

}

/**
 * Dumps the UTree in the '()' notation.
 */
void UTree::dump(UNode* node) const {
    if(node == nullptr) return;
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
void UTree::updateHeight(UNode* node) {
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
int UTree::checkImbalance(UNode* node) {
    int nodeLeftHeight = 0;
    int nodeRightHeight = 0;

    if (node->_left != nullptr)
        nodeLeftHeight = node->_left->_height;

    if (node->_right != nullptr)
        nodeRightHeight = node->_right->_height;

    return nodeLeftHeight-nodeRightHeight;
}

//----------------
/**
 * Begins and manages the rebalance procedure for an AVL tree (pass by reference).
 * @param node UNode object where an imbalance occurred
 */
//void UTree::rebalance(UNode*& node) {
//
//// -- OR --
//}

/**
 * Begins and manages the rebalance procedure for an AVL tree (returns a pointer).
 * @param node UNode object where an imbalance occurred
 * @return UNode object replacing the unbalanced node's position in the tree
 */
UNode* UTree::rebalance(UNode* node) {
    int balance = checkImbalance(node);

    UNode * aNodeRRValue = nullptr;
    UNode * aNodeLLValue = nullptr;
    UNode * aNodeRLValue = nullptr;
    UNode * aNodeLRValue = nullptr;

    if (node->_right != nullptr){
        if(node->_right->_right != nullptr)
            aNodeRRValue = node->_right->_right;
    }
    if (node->_left != nullptr){
        if(node->_left->_left != nullptr)
            aNodeLLValue = node->_left->_left;
    }
    if (node->_right != nullptr){
        if(node->_right->_left != nullptr)
            aNodeRLValue = node->_right->_left;
    }
    if (node->_left != nullptr){
        if(node->_left->_right != nullptr)
            aNodeLRValue = node->_left->_right;
    }


    // identify which rotation
    // right right
    if(balance < -1 && aNodeRRValue != nullptr){
        cout << "right right" << endl;
        return leftRotation(node); // this is wrong, left rotation should take in the lowest problem node
    }

    // left left
    if(balance > 1 && aNodeLLValue != nullptr){
        cout << "left left" << endl;
        return rightRotation(node);
    }

    // right left
    if(balance < -1 && aNodeRLValue != nullptr){
        cout << "right left" << endl;
        node->_right = rightRotation(node->_right);
        return leftRotation(node);
    }

    //left right
    if(balance > 1 && aNodeLRValue != nullptr){
        cout << "left right" << endl;
        node->_left = leftRotation(node->_left);
        return rightRotation(node);
    }
}

void UTree::checkAndRebalance(UNode *currNode) {
    if (currNode == nullptr)
        return;

    checkAndRebalance(currNode->_left);

    if (abs(checkImbalance(currNode)) > 1 && currNode == _root) { // root case
        _root = rebalance(currNode);
    }
    if (currNode->_left != nullptr) {
        if (abs(checkImbalance(currNode->_left)) > 1){
            currNode->_left = rebalance(currNode->_left);
        }
    }
    if (currNode->_right != nullptr) {
        if (abs(checkImbalance(currNode->_right)) > 1){
            currNode->_right = rebalance(currNode->_right);
        }
    }

    checkAndRebalance(currNode->_right);

    updateHeight(_root); // update size
    int i = 0;
}

UNode *UTree::leftRotation(UNode * currNode) {
    UNode * grandParent = currNode;
    UNode * parent = currNode->_right;
    UNode * child = currNode->_right->_right;

    UNode * childZero = grandParent->_left; // stays same
    UNode * childOne = parent->_left;
    if(child != nullptr){
        UNode * childTwo = child->_left; // stays same
        UNode * childThree = child->_right; // stays same
    }



    parent->_left = grandParent;

    grandParent->_right = childOne;

    grandParent->_height = 1;
    parent->_height = 2;
    if(child != nullptr)
        child->_height = 1;

    return parent;
}

UNode *UTree::rightRotation(UNode *currNode) {
    UNode * grandParent = currNode;
    UNode * parent = currNode->_left;
    UNode * child = currNode->_left->_left;

    if(child != nullptr){
        UNode * childZero = child->_left; // stays same
        UNode * childOne = child->_right; //stays same
    }
    UNode * childTwo = parent->_right;
    UNode * childThree = grandParent->_right; // stays same



    parent->_right = grandParent;

    grandParent->_left = childTwo;

    grandParent->_height = 1;
    parent->_height = 2;
    if(child != nullptr)
        child->_height = 1;

    return parent;
}
//----------------
// TODO: make sure my traversals are in order
// TODO: fix left pointer problem in children
// delete memory