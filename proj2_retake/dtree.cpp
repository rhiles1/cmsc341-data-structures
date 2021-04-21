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
DTree& DTree::operator=(const DTree& rhs) {
    if (this != &rhs) {
        clear(_root); // deletes old memory
        // copy rebalance,
        this->inOrderReturn(rhs._root);
    }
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
        if (!insertHelper(_root, newAcct)) // non-root case
            return false;
    } catch (std::runtime_error e) { // disc. already exists
        cout << e.what() << endl;
        return false;
    }

    updateNumVacant(_root); // update number of vacant nodes
    updateSize(_root); // update size

    checkAndReBalance(_root);
    return true;
}

bool DTree::insertHelper(DNode * currNode, Account newAccount) { // my helper fnc.
    if (_root == nullptr) {
        _root = new DNode(newAccount);
    } else if (newAccount._disc == currNode->_account._disc && !currNode->_vacant) { // disc. already exists
         throw std::runtime_error("Discriminator already exists! ");
    } else if (currNode->_vacant) { // account can be placed in vacant node under 2 cond.
        if (!retrieve(newAccount._disc)) {
            currNode->_vacant = false;
            updateSize(_root);
            updateNumVacant(_root);
            if (!checkImbalance(_root)) {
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

void DTree::checkAndReBalance(DNode * currNode) {
    if (currNode == nullptr)
        return;

    checkAndReBalance(currNode->_left);
    checkAndReBalance(currNode->_right);

    if (checkImbalance(currNode) && currNode == _root) { // root case
        _root = rebalance(currNode, _root);
    }
    if (currNode->_left != nullptr) {
        if (checkImbalance(currNode->_left)){
            currNode->_left = rebalance(currNode->_left, currNode);
        }
    }
    if (currNode->_right != nullptr) {
        if (checkImbalance(currNode->_right)){
            currNode->_right = rebalance(currNode->_right, currNode);
        }
    }


    updateNumVacant(_root); // update number of vacant nodes
    updateSize(_root); // update size
}

/**
 * Removes the specified DNode from the tree.
 * @param disc discriminator to match
 * @param removed DNode object to hold removed account
 * @return true if an account was removed, false otherwise
 */
bool DTree::remove(int disc, DNode*& removed) {
    if (removed == nullptr)
        return false;

    if (disc == removed->_account._disc) {
        removed->_vacant = true;
        removed->_numVacant++;
        updateNumVacant(_root);
        updateSize(_root);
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
void DTree::clear(DNode * currNode) {
    if(currNode == nullptr){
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
    // make helper fnc.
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
    return _root->_size;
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
 * @return (can change) returns true if an imbalance occured, false otherwise
 */
bool DTree::checkImbalance(DNode* node) {
    int nodeLeftSize = 0;
    int nodeRightSize = 0;

    if (node->_left != nullptr)
        nodeLeftSize = node->_left->_size;

    if (node->_right != nullptr)
        nodeRightSize = node->_right->_size;

    if ((nodeRightSize >= nodeLeftSize*1.5 || nodeLeftSize >= nodeRightSize*1.5)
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
//void DTree::rebalance(DNode*& node) {
//
//}
// -- OR --

/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (returns a pointer).
 * @param node DNode root of the subtree to balance
 * @return DNode root of the balanced subtree
 */
DNode* DTree::rebalance(DNode*& currNode, DNode*& nodeParent) {
    int arraySize = currNode->_size;
    DNode ** tempArray = new DNode*[currNode->_size+1];
    popNode(currNode, tempArray, 0);
    for (int i = 0; i < arraySize; ++i) {
        tempArray[i]->_left = nullptr;
        tempArray[i]->_right = nullptr;
    }

    DNode * returnNode = tempArray[currNode->_size / 2];

    if (currNode == _root){
        _root = nullptr;
    }
    else{
        // parent->left or parent->right == nullptr
        if (nodeParent->_left == currNode){
            nodeParent->_left = nullptr;
        } else {
            nodeParent->_right = nullptr;
        }
    }

    rebalanceReInsert(0, arraySize, tempArray, arraySize, nodeParent);

    //clear(currNode);
    delete [] tempArray;
    return returnNode;
}

int DTree::popNode(DNode *currNode, DNode **&tempArray, int currIndex) {
    if (currNode == nullptr)
        return 0;

    if (currNode->_left != nullptr){
        currIndex = popNode(currNode->_left, tempArray, currIndex);
    }

    DNode * currNodeRight = currNode->_right;
    if (!currNode->_vacant){
        tempArray[currIndex++] = currNode;
    } else {
        delete currNode;
    }

    if (currNodeRight != nullptr){
        currIndex = popNode(currNode->_right, tempArray, currIndex);
    }

    return currIndex;
}

void DTree::rebalanceReInsert(int lower, int upper, DNode **array, int arraySize, DNode*& nodeParent) {
    int middle = (lower + upper)/2;

    // base case
    if (lower > upper || middle >= arraySize){
        return;
    }

    insertHelper(nodeParent, array[middle]); // TODO: arraySize is causing issue... look into my sorting situation

    rebalanceReInsert(lower, middle-1, array, arraySize, nodeParent);
    rebalanceReInsert(middle+1, upper, array, arraySize, nodeParent);
}

bool DTree::insertHelper(DNode *currNode, DNode * nodeToInsert) {
    if (_root == nullptr) {
        _root = nodeToInsert;
    } else if (nodeToInsert->_account._disc == currNode->_account._disc) {
        throw std::runtime_error("Discriminator  already exists!");
    } else if (nodeToInsert->_account._disc > currNode->_account._disc){ // right case
        if (currNode->_right == nullptr){
            currNode->_right = nodeToInsert;
        } else {
            insertHelper(currNode->_right, nodeToInsert);
        }
    } else { // left case
        if (currNode->_left == nullptr){
            currNode->_left = nodeToInsert;
        } else {
            insertHelper(currNode->_left, nodeToInsert);
        }
    }
    return true;
}

DNode *DTree::inOrderReturn(DNode *currNode) {
    if (currNode == nullptr)
        return nullptr;

    inOrderReturn(currNode->_left);

    insert(currNode->_account);

    inOrderReturn(currNode->_right);
}

//----------------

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