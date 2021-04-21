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
}

/**
 * Overloaded assignment operator, makes a deep copy of a DTree.
 * @param rhs Source DTree to copy
 * @return Deep copy of rhs
 */
DTree& DTree::operator=(const DTree& rhs) {
    // 
}

/**
 * Dynamically allocates a new DNode in the tree. 
 * Should also update heights and detect imbalances in the traversal path
 * an insertion.
 * @param newAcct Account object to be contained within the new DNode
 * @return true if the account was inserted, false otherwise
 */
bool DTree::insert(Account newAcct) {
    if (_root == nullptr) { // root case
        _root = new DNode(newAcct);
    }
    else {
        try {
            if (!insertHelper(_root, newAcct)) // non-root case
                return false;
        } catch (std::runtime_error e) { // disc. already exists
            cout << e.what() << endl;
            return false;
        }
    }

    updateSize(_root); // update size
    updateNumVacant(_root); // update number of vacant nodes
    if (!checkImbalance(_root)) { // check for imbalance (checkImbalance)
        // find imbalance subtree
        rebalance(_root);
        updateSize(_root);
        updateNumVacant(_root);
    }
    return true;
}

bool DTree::insertHelper(DNode * currNode, Account newAccount) { // my helper fnc.
    if (newAccount._disc == currNode->_account._disc && !currNode->_vacant){ // disc. already exists
        throw std::runtime_error("Discriminator already exists! ");
    } else if (currNode->_vacant) { // account can be placed in vacant node under 2 cond.
        if (!retrieve(newAccount._disc)) {
            currNode->_vacant = false;
            updateSize(_root);
            updateNumVacant(_root);
            if (checkImbalance(_root)) {
                currNode->_account = newAccount;
                return true;
            } else {
                currNode->_vacant = true;
                updateSize(_root);
                updateNumVacant(_root);
                return false;
            }
        }
    } else if (newAccount._disc > currNode->_account._disc){ // right case
        if (currNode->_right == nullptr){
            currNode->_right = new DNode(newAccount);
        } else {
            insertHelper(currNode->_right, newAccount);
        }
    } else { // left case
        if (currNode->_left == nullptr){
            currNode->_left = new DNode(newAccount);
        } else {
            insertHelper(currNode->_left, newAccount);
        }
    }
    return true;
}

/**
 * Removes the specified DNode from the tree.
 * @param disc discriminator to match
 * @param removed DNode object to hold removed account
 * @return true if an account was removed, false otherwise
 */
bool DTree::remove(int disc, DNode*& removed) {
    if (disc == removed->_account._disc) {
        removed->_vacant = true;
        removed->_numVacant++;
        updateNumVacant(_root);
        return true;
    } else if(disc > removed->_account._disc) { // right case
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
DNode* DTree::retrieve(int disc) {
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
void DTree::clear(DNode * root) {
    if(root == nullptr){
        return;
    }
    clear(root->_left);
    clear(root->_right);

    delete root;
}

/**
 * Prints all accounts' details within the DTree.
 */
void DTree::printAccounts() const {

}

/**
 * Dump the DTree in the '()' notation.
 */
void DTree::dump(DNode* node) const {
    if(node == nullptr) return;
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

}

int DTree::getNumUsersHelper(DNode *currNode, int currCount) {
    return 0;
}

/**
 * Updates the size of a node based on the imedaite children's sizes
 * @param node DNode object in which the size will be updated
 */
void DTree::updateSize(DNode* node) {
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
void DTree::updateNumVacant(DNode* node) {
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
 * @return (can change) returns true if an imbalance occurred, false otherwise
 */
bool DTree::checkImbalance(DNode* node) {
    if (node == nullptr)
        return true;

    checkImbalance(node->_left);

    if (node->safeBalanceChecker()) {
        return false;
    }

    checkImbalance(node->_right);
}

//----------------
/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (pass by reference).
 * @param node DNode root of the subtree to balance
 */
void DTree::rebalance(DNode*& node) {
    if (node == nullptr)
        return;

    rebalance(node->_left);

    if (node->safeBalanceChecker() && node == _root) { // root case
        _root = rebalanceHelper(node);
    }
    else if (node->_left != nullptr) {
        if (node->_left->safeBalanceChecker()){
            node->_left = rebalanceHelper(node->_left);
        }
    } else if (node->_right != nullptr) {
        if (node->_right->safeBalanceChecker()){
            node->_right = rebalanceHelper(node->_right);
        }
    }

    rebalance(node->_right);
}

void DTree::rebalanceReInsert(int lower, int upper, DNode ** array, int arraySize) {
    int middle = (lower + upper)/2;

    // base case
    if (lower > upper || middle >= arraySize){
        return;
    }

    if (array[middle] != nullptr)
        _root->DNodeInsertExistingNode(array[middle]);

    rebalanceReInsert(lower, middle-1, array, arraySize);
    rebalanceReInsert(middle+1, upper, array, arraySize);
}

void DNode::DNodeInsertExistingNode(DNode * currNode) {
    currNode->_left = nullptr;
    currNode->_right = nullptr;

    if (currNode->_account._disc == _account._disc){
//        _account = currNode->_account; // updates
        // or throw exception();
    } else if (currNode->_account._disc > _account._disc){
        // insert on right
        if (_right == nullptr){
            _right = currNode;
        } else {
            _right->DNodeInsertExistingNode(currNode);
        }
    } else {
        // insert of the left
        if (_left == nullptr){
            _left = currNode;
        } else {
            _left->DNodeInsertExistingNode(currNode);
        }
    }
}

int DTree::popNode(DNode * currNode, DNode **& tempArray, int currIndex) {
    if (currNode->_left != nullptr){
        currIndex = popNode(currNode->_left, tempArray, currIndex);
    }
    if (!currNode->_vacant)
        tempArray[currIndex++] = currNode;
    if (currNode->_right != nullptr){
        currIndex = popNode(currNode->_right, tempArray, currIndex);
    }
    return currIndex;
}

DNode * DTree::rebalanceHelper(DNode*& node) {
    // this is the issue node
    int arraySize = node->_size;
    DNode ** tempArray = new DNode*[node->_size + 1];
    popNode(node, tempArray, 0);
    // vacant helper (if vacant delete, otherwise set children to nullptr)
    vacantHelper(node);
    // keep track of before currNode => if currNode == root, then beforeCurrNode
    // == _root

    // make recursive index function that calls new insert function
    if (node == _root) {
        _root = tempArray[node->_size / 2];
        _root->_left = nullptr;
        _root->_right = nullptr;
    }
    rebalanceReInsert(0, arraySize, tempArray, arraySize);
    DNode * returnNode = tempArray[node->_size / 2];
    delete [] tempArray;
    return returnNode;
}

void DTree::vacantHelper(DNode * currNode) {
    if (currNode == nullptr)
        return;

    vacantHelper(currNode->_left);

    vacantHelper(currNode->_right);

    if (currNode->_vacant){
        delete currNode;
    } else {
        currNode->_left = nullptr;
        currNode->_right = nullptr;
    }
}

/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (returns a pointer).
 * @param node DNode root of the subtree to balance
 * @return DNode root of the balanced subtree
 */
//DNode* DTree::rebalance(DNode*& node) {
    
//}

/**
 * Overloaded << operator for an Account to print out the account details
 * @param sout ostream object
 * @param acct Account objec to print
 * @return ostream object containing stream of account details
 */
ostream& operator<<(ostream& sout, const Account& acct) {
    sout << "Account name: " << acct.getUsername() << 
            "\n\tDiscriminator: " << acct.getDiscriminator() <<
            "\n\tNitro: " << acct.hasNitro() << 
            "\n\tBadge: " << acct.getBadge() << 
            "\n\tStatus: " << acct.getStatus();
    return sout;
}

bool DNode::safeBalanceChecker() {
    int nodeLeftSize = 0;
    int nodeRightSize = 0;

    if (_left != nullptr)
        nodeLeftSize = _left->_size;

    if (_right != nullptr)
        nodeRightSize = _right->_size;

    if ((nodeRightSize >= nodeLeftSize*1.5 || nodeLeftSize >= nodeRightSize*1.5)
    && (nodeRightSize > 4 || nodeLeftSize > 4)) {
        return true;
    } else {
        return false;
    }
}

// TODO: fix rebalance when subtree isn't root
// TODO: finish helper fncs

// Review each method against the project specification and add tests as each operation is implemented.