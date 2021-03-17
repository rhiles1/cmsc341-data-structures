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

}

/**
 * Overloaded assignment operator, makes a deep copy of a DTree.
 * @param rhs Source DTree to copy
 * @return Deep copy of rhs
 */
DTree& DTree::operator=(const DTree& rhs) {

}

/**
 * Dynamically allocates a new DNode in the tree. 
 * Should also update heights and detect imbalances in the traversal path
 * an insertion.
 * @param newAcct Account object to be contained within the new DNode
 * @return true if the account was inserted, false otherwise
 */
bool DTree::insert(Account newAcct) {
    if (_root == nullptr)
        _root = new DNode(newAcct);
    else
        _root->DNodeInsert(newAcct);

    // update size
    updateSize(_root);
    // update number of vacant nodes
    // check for imbalance (checkImbalance)
    if(!checkImbalance(_root)){
        // find imbalance subtree
        rebalance(_root);
    }

    return true;
}

void DNode::DNodeInsert(Account newAccount) {
    if (newAccount._disc == _account._disc){
        // m_value = value; // updates
        // or throw exception();
    } else if (newAccount._disc > _account._disc){
        // insert on right
        if (_right == nullptr){
            _right = new DNode(newAccount);
        } else {
            _right->DNodeInsert(newAccount);
        }
    } else {
        // insert of the left
        if (_left == nullptr){
            _left = new DNode(newAccount);
        } else {
            _left->DNodeInsert(newAccount);
        }
    }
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
    if (currNode->_account._disc == disc) {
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
void DTree::clear() {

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

    if (node->_left != nullptr)
        nodeLeftSize = node->_left->_size;

    if (node->_right != nullptr)
        nodeRightSize = node->_right->_size;

    node->_size = nodeLeftSize + nodeRightSize + 1;
}


/**
 * Updates the number of vacant nodes in a node's subtree based on the immediate children
 * @param node DNode object in which the number of vacant nodes in the subtree will be updated
 */
void DTree::updateNumVacant(DNode* node) {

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
        cout << "imbalance!!!!" << endl;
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

    if (node->safeBalanceChecker()) {
        // this is the issue node
        DNode ** tempArray = new DNode*[node->_size];
        popNode(node, tempArray);
        cout << "Middle: " << tempArray[node->_size/2]->_account._disc << endl;
        // keep track of before currNode => if currNode == root, then beforeCurrNode
        // == _root
        if (node == _root){
            _root = tempArray[node->_size/2];
            _root->_left = nullptr;
            _root->_right = nullptr;
            // make recursive index function that calls new insert function
        }
    }

    rebalance(node->_right);
}

void DTree::popNode(DNode * currNode, DNode **& tempArray) {
    if (currNode == nullptr)
        return;

    popNode(currNode->_left, tempArray);

    int tryNum = 0;
    while (tempArray[tryNum] != nullptr){
        tryNum++;
    }
    tempArray[tryNum] = currNode;


    popNode(currNode->_right, tempArray);
}

// -- OR --

/**
 * Begins and manages the rebalancing process for a 'Discrd' tree (returns a pointer).
 * @param node DNode root of the subtree to balance
 * @return DNode root of the balanced subtree
 */
//DNode* DTree::rebalance(DNode*& node) {
    
//}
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