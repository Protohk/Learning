#include <iostream>

class TreeNode{
    public:
        int data;
        TreeNode *left = nullptr;
        TreeNode *right = nullptr;

    TreeNode(int data) : data(data){}
};

void preOrderTraversal(TreeNode *node){
    if(node){
        std::cout << node->data << ", ";
        preOrderTraversal(node->left);
        preOrderTraversal(node->right);    
    }
}

void inOrderTraversal(TreeNode *node){
    if(node){
        inOrderTraversal(node->left);
        std::cout << node->data << ", ";
        inOrderTraversal(node->right);    
    }
}

void postOrderTraversal(TreeNode *node){
    if(node){
        postOrderTraversal(node->left);
        postOrderTraversal(node->right);
        std::cout << node->data << ", ";    
    }
}

void findInteger(TreeNode *node, int searchInt){
    while(node->data != searchInt){

        if(searchInt < node->data){
            node = node->left;
            if(!node){
                std::cout << "Not found... ";
                break;
            }
        }
        else{
            node = node->right;
            if(!node){
                std::cout << "Not found... ";
                break;
            }
        }
    }
    std::cout << "Your Integer: " << node->data;
}

void insertNode(TreeNode *&node, TreeNode *newNode){
    if(!node){
        node = newNode;
    }
    else if(newNode->data < node->data){
        insertNode(node->left, newNode);
    }
    else{
        insertNode(node->right, newNode);
    }
}

TreeNode findMinimum(TreeNode *node){
    while(node->left){
        node = node->left;
    }
    return *node;
}

int main(){

    TreeNode* root = new TreeNode(13);
    TreeNode node7(7);
    TreeNode node15(15);
    TreeNode node3(3);
    TreeNode node8(8);
    TreeNode node14(14);
    TreeNode node19(19);
    TreeNode node18(18);

    root->left = &node7;
    root->right = &node15;

    node7.left = &node3;
    node7.right = &node8;

    node15.left = &node14;
    node15.right = &node19;

    node19.left = &node18;

    //std::cout << "root.right.left.data: " << root.right->left->data;
    TreeNode newNode(16);
    insertNode(root, &newNode);

    std::cout << "PreOrderTraversal: ";
    preOrderTraversal(root);
    std::cout << "\n";

    std::cout << "InOrderTraversal: ";
    inOrderTraversal(root);
    std::cout << "\n";

    std::cout << "PostOrderTraversal: ";
    postOrderTraversal(root);
    std::cout << "\n";

    findInteger(root, 18);

    std::cout << "\nMinimumValue: " << findMinimum(root).data;

    return 0;
}