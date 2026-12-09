class BSTIterator {
public:
    stack<TreeNode*> s;

    void storeleftNode(TreeNode* root){
        while(root != NULL){
            s.push(root);
            root = root->left; 
        }
    }

    BSTIterator(TreeNode* root) {
        storeleftNode(root);
    }
    
    int next() {
        TreeNode* ans = s.top();
        s.pop();

        storeleftNode(ans->right);
        return ans->val;
    }
    
    bool hasNext() {
        if(s.size() <= 0){
            return false; 
        }
        return true;
    }
};