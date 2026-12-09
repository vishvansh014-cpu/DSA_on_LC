class Solution {
public:

    TreeNode* prev = NULL;
    TreeNode* first = NULL;
    TreeNode* sec = NULL;
    void inorder(TreeNode* root){
        if(root == NULL){
            return;
        }
        inorder(root->left);
        if(prev != NULL && root->val < prev->val){
            if(!first){
                first = prev;
            }
            sec = root;
        }
        prev = root;
        inorder(root->right);
    }

    void recoverTree(TreeNode* root) {
        if(root == NULL){
            return;
        }
        inorder(root);

        int temp = first->val;
        first->val = sec->val;
        sec->val = temp;     
    }
};