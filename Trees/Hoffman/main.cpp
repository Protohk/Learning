#include <iostream>
#include <vector>

struct TreeNode{
    char letter = -1;
    int count = -1;
    TreeNode *right = nullptr;
    TreeNode *left = nullptr;
};

void preOrderTraversal(TreeNode *node){
    if(node){
        if(node->letter < 0){
            std::cout << "Node is parent \n";
        }
        else{
            std::cout << "Node Letter: " << node->letter << '\n';
        }
        preOrderTraversal(node->left);
        preOrderTraversal(node->right);    
    }
}

std::pair<int, bool> is_in(char character, std::vector<TreeNode*> vec){
    
    for(int i=0; i<vec.size(); i++){
        if(vec[i]->letter == character){
            return {i, true};
        }
    }
    return {-1, false};
}

std::vector<TreeNode*> countOccurences(std::string str){
    std::vector<TreeNode*> vec;
    
    for(char c : str){
        auto [index, boolean] = is_in(c, vec);
        if(!boolean){
            
            TreeNode *newAdd = new TreeNode;
            newAdd->count = 1;
            newAdd->letter = c;
            vec.emplace_back(newAdd);
            
        }

        else{
            std::cout << "Count Step3";
            vec[index]->count = vec[index]->count + 1;
        }
    }
    return vec;
}

std::vector<TreeNode*> sort_letterCountArray(std::vector<TreeNode*> arr){
    int currentSmallestOccurance = 9999999;
    for(int i=0; i<arr.size(); i++){
        for(int j=0; j<arr.size(); j++){
            if(i != j){
                if(arr[i]->count < arr[j]->count){
                    TreeNode *temp = arr[i];
                    arr[i] = arr[j];
                    arr[j] = temp;
                }
            }
        }
    }
    return arr;
}

TreeNode* buildHoffmanTree(std::vector<TreeNode*> nodes){
    while(nodes.size() > 1){
        nodes = sort_letterCountArray(nodes);
        TreeNode *left = nodes[0];
        TreeNode *right = nodes[1];
        nodes.erase(nodes.begin());
        nodes.erase(nodes.begin());

        TreeNode *merged = new TreeNode;
        merged->count = left->count + right->count;
        merged->letter = '\0';
        merged->left = left;
        merged->right = right;
        nodes.emplace_back(merged);
    } 

    return nodes[0];
}

int main(){
    std::string str = "lossless";
    std::vector<TreeNode*> vec = countOccurences(str);
    
    vec = sort_letterCountArray(vec);


    TreeNode *root = buildHoffmanTree(vec);
    preOrderTraversal(root);

    for(int i=0; i<vec.size(); i++){
        std::cout << "Letter: " << vec[i]->letter << " ocurred: " << vec[i]->count << " times." << '\n';
    }
    

    return 0;
}