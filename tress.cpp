#include <bits/stdc++.h>
using namespace std;

// Declaration of Node
// class TreeNode
// {
// public:
//     int data;
//     TreeNode *left;
//     TreeNode *right;

//     TreeNode(int value)
//     {
//         data = value;
//         left = nullptr;
//         right = nullptr;
//     }
// };

// Same as class but The only default difference is that members of a struct are public by default, while members of a class are private by default.
// Declaration of Node
// struct TreeNode
// {
//     int data;
//     TreeNode *left;
//     TreeNode *right;

//     TreeNode(int value)
//     {
//         data = value;
//         left = nullptr;
//         right = nullptr;
//     }
// };

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class PreTraverseSolution
{
public:
    void pretraverse(TreeNode *root, vector<int> &arr)
    {
        if (root == nullptr)
        {
            return;
        }
        arr.push_back(root->val);
        pretraverse(root->left, arr);
        pretraverse(root->right, arr);
    }

    vector<int> preorderTraversal(TreeNode *root)
    {
        vector<int> ans;
        pretraverse(root, ans);
        return ans;
    }
};

TreeNode *buildTree(vector<string> &arr)
{
    if (arr.empty() || arr[0] == "NULL")
        return nullptr;

    TreeNode *root = new TreeNode(stoi(arr[0]));
    queue<TreeNode *> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < arr.size())
    {
        TreeNode *curr = q.front();
        q.pop();

        // Left child
        if (arr[i] != "NULL")
        {
            curr->left = new TreeNode(stoi(arr[i]));
            q.push(curr->left);
        }
        i++;

        // Right child
        if (i < arr.size() && arr[i] != "NULL")
        {
            curr->right = new TreeNode(stoi(arr[i]));
            q.push(curr->right);
        }
        i++;
    }

    return root;
}
class Solution
{
public:
    void all_pre_in_post_Traversels(TreeNode *root)
    {
        vector<int> pre, in, post;
        stack<pair<TreeNode *, int>> st;
        if (root == nullptr)
            return;
        st.push({root, 1});
        while (!st.empty())
        {
            pair<TreeNode *, int> it = st.top();
            st.pop();

            if (it.second == 1)
            {
                pre.push_back(it.first->val);
                it.second++;
                st.push(it);
                if (it.first->left != nullptr)
                {
                    st.push({it.first->left, 1});
                }
            }

            else if (it.second == 2)
            {
                in.push_back(it.first->val);
                it.second++;
                st.push(it);
                if (it.first->right != nullptr)
                {
                    st.push({it.first->right, 1});
                }
            }
            else if (it.second == 3)
            {
                post.push_back(it.first->val);
            }
        }

        cout << "preorder: " << endl;
        for (auto i : pre)
        {
            cout << i << " ";
        }
        cout << endl;
        cout << "inorder: " << endl;
        for (auto i : in)
        {
            cout << i << " ";
        }
        cout << endl;
        cout << "postorder: " << endl;
        for (auto i : post)
        {
            cout << i << " ";
        }
    }

    int height_of_binary_tree_recursive(TreeNode *root)
    {
        // Time Complexity = O(n)
        // Space Complexity = O(n)
        if (root == nullptr)
            return 0;
        int lh = height_of_binary_tree_recursive(root->left);
        int rh = height_of_binary_tree_recursive(root->right);
        return 1 + max(lh, rh);
    }

    int height_of_binary_tree(TreeNode *root)
    {
        // Time Complexity = O(n)
        // Space Complexity = O(n)
        int ans = 0;
        if (root == nullptr)
            return ans;
        queue<TreeNode *> q;
        q.push(root);
        while (!q.empty())
        {
            ans++;
            int n = q.size();
            for (int i = 0; i < n; i++)
            {
                TreeNode *curr = q.front();
                q.pop();
                if (curr->left != nullptr)
                    q.push(curr->left);
                if (curr->right != nullptr)
                    q.push(curr->right);
            }
        }
        return ans;
    }

    int checkWhetheritIsBalancedBinaryTree(TreeNode *root)
    {
        // Time Complexity = O(n)
        // Space Complexity = O(n)
        if (root == nullptr)
            return 0;
        int lh = checkWhetheritIsBalancedBinaryTree(root->left);
        int rh = checkWhetheritIsBalancedBinaryTree(root->right);
        if (lh == -1 || rh == -1)
            return -1;
        if (abs(lh - rh) > 1)
            return -1;
        return 1 + max(lh, rh);
    }

    pair<int, int> DiameterOfBinaryTree(TreeNode *root, int diameter)
    {
        // Time Complexity = O(n)
        // Space Complexity = O(n)
        if (root == nullptr)
            return {0, 0};
        pair<int, int> lh = DiameterOfBinaryTree(root->left, diameter);
        pair<int, int> rh = DiameterOfBinaryTree(root->right, diameter);

        return {1 + max(lh.first, rh.first), max(diameter, lh.first + rh.first)};
    }

    int maxPathSum(TreeNode *root, int &maxi)
    {

        // Base case: An empty subtree contributes 0.
        if (root == nullptr)
            return 0;

        // Calculate maximum path sum from left and right subtrees.
        int lsum = maxPathSum(root->left, maxi);
        int rsum = maxPathSum(root->right, maxi);

        // Ignore negative contributions because including them
        // would decrease the path sum.
        lsum = max(0, lsum);
        rsum = max(0, rsum);

        // Maximum path passing through the current node.
        // This path can include both left and right subtrees.
        int currentPath = lsum + rsum + root->val;

        // Update the global maximum path sum.
        maxi = max(maxi, currentPath);

        // Return the maximum one-sided path sum to the parent.
        // We cannot return both branches because that would
        // create a fork, which cannot be extended as a single path.
        return root->val + max(lsum, rsum);
    }

    bool isBinaryTreeIdentical(TreeNode *root1, TreeNode *root2)
    {
        // If either node is NULL, both must be NULL.
        if (root1 == nullptr || root2 == nullptr)
        {
            return root1 == root2;
        }

        // Check:
        // 1. Current node values are equal.
        // 2. Left subtrees are identical.
        // 3. Right subtrees are identical.
        return (root1->val == root2->val) &&
               isBinaryTreeIdentical(root1->left, root2->left) &&
               isBinaryTreeIdentical(root1->right, root2->right);
    }

    vector<vector<int>> zigzagLevelOrder(TreeNode *root)
    {
        // TC = O(N);
        // SC = O(N);

        // Stores the final zigzag level-order traversal.
        vector<vector<int>> result;

        // If the tree is empty, return an empty result.
        if (root == nullptr)
            return result;

        // Queue is used to perform level-order traversal (BFS).
        queue<TreeNode *> q;
        q.push(root);

        // Controls the direction in which nodes are stored at each level.
        // true  -> Left to Right
        // false -> Right to Left
        bool leftToRight = true;

        while (!q.empty())
        {

            // Number of nodes present at the current level.
            int levelSize = q.size();

            // Create a vector to store all nodes of the current level.
            vector<int> currentLevel(levelSize);

            for (int i = 0; i < levelSize; i++)
            {

                // Get and remove the front node from the queue.
                TreeNode *currentNode = q.front();
                q.pop();

                // Decide the index based on the current traversal direction.
                // Left to Right: store at index i.
                // Right to Left: store at index levelSize - 1 - i.
                int index = leftToRight ? i : levelSize - 1 - i;

                currentLevel[index] = currentNode->val;

                // Add left and right children for processing at the next level.
                if (currentNode->left != nullptr)
                    q.push(currentNode->left);

                if (currentNode->right != nullptr)
                    q.push(currentNode->right);
            }

            // Reverse the traversal direction for the next level.
            leftToRight = !leftToRight;

            // Add the completed level to the final result.
            result.push_back(currentLevel);
        }

        return result;
    }
};

int main()
{
    // int n;
    // cin >> n;
    // int k;
    // cin >> k;
    // vector<int> array(n);
    // for (int i = 0; i < n; i++)
    // {
    //     cin >> array[i];
    // }

    // int ans = Search_Element_in_Rotated_Sorted_Array(array, n, k);
    // cout << "The index of the element in the rotated sorted array is: " << ans;

    int n;
    cin >> n;

    vector<string> arr(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    TreeNode *root = buildTree(arr);

    Solution obj;
    vector<vector<int>> ans = obj.zigzagLevelOrder(root);

    for (int i = 0; i < ans.size(); i++)
    {
        for (auto j : ans[i])
        {
            cout << j << " ";
        }
        cout << endl;
    }

    // vector<string> arr1(n), arr2(n);
    // for (int i = 0; i < n; i++)
    // {
    //     cin >> arr1[i];
    // }
    // for (int i = 0; i < n; i++)
    // {
    //     cin >> arr2[i];
    // }

    // TreeNode *root1 = buildTree(arr1);
    // TreeNode *root2 = buildTree(arr2);

    // Solution obj;
    // bool ans = obj.isBinaryTreeIdentical(root1, root2);
    // if (ans)
    //     cout << "Both trees are identical.";
    // else
    //     cout << "Both trees are not identical.";

    // // INT_MIN handles trees containing only negative values.
    // int ans = INT_MIN;

    // obj.maxPathSum(root, ans);

    // cout << "Maximum Path Sum of Binary Tree: " << ans;

    // pair<int, int> ans = obj.DiameterOfBinaryTree(root, 0);
    // cout << "Diameter of Binary Tree: " << ans.second;
    // int ans = obj.checkWhetheritIsBalancedBinaryTree(root);
    // if (ans == -1)
    // {
    //     cout << "Not a Balanced Binary tree";
    // }
    // else
    // {
    //     cout << "Balanced Binary tree";
    // }
    // int ans = obj.height_of_binary_tree(root);
    // int ans = obj.height_of_binary_tree_recursive(root);
    // cout << "Height of this binary tree is: " << ans;
    // obj.all_pre_in_post_Traversels(root);

    return 0;
}