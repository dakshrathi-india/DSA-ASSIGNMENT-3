#include <iostream>
#include <string>

using namespace std;

/*
file node structure
1) fname -> name of the file
2) left Pointer ->point to the left child
3) right Pointer -> point to the right child
4) height -> height of the file node 

for this node we assume that a filename is unique
*/
class TreeNode{
    public:
        string fname;
        int fsize;
        int height;

        TreeNode* left;
        TreeNode* right;

        //parameterized constructor 
        TreeNode(string fname, int fsize){
            this->fname = fname;
            this->fsize = fsize;
            height = 1;
            left = nullptr;
            right = nullptr;
        }
};


/*
this CLASS contains the code for:
1) finding the priority of a character
2) comparing the file priority for two different files
3) checking whether a given file name is valid or not
4) updating the height 
5) finding the balance factor
6) finding the inorder predecessor
7) leftRotation
8) rightRotation
9) 4 types of rotation(LL, LR, RR, Rl)
10) rebalancing a node after operation
11) inserting a node
12) deleting a node
13) searching a node
14) finding the node having the min priority of file name(findMin)
15) finding the node having the max priority of file name(findMax)
16) display all the nodes (according to the inorder traversal)
*/
class FileManagmentSystem{
    public:
        TreeNode* HEAD = nullptr;

        //constructor
        FileManagmentSystem(){}        

        /*
        allowed characters in a file name:
        1) A-Z  [priority 1]
        2) a-z  [priority 1]
        3) 0-9  [priority 2]
        4) '_' and '.' and '-'  [priority 3]
        */

        int priority(char &c){
            if(c == '_' || c == '.' || c == '-')
                return 3;

            else if(isdigit(c))
                return 2;

            else if(isalpha(c))
                return 1;

            //the character doesn't belong to the allowed characters
            else    
                return -1;
        }


        /*
        comparison of file names (character by character):
        1) the file which has a character of higher priority first , will get a higher priority
        2) in case both have characters of the same priority, then we will compare there ASCII code 
        the one with a higher ASCII code will be of higher priority
        3) in case all the characters are equal, then the longer file name will get a higher priority
        */

        //this function is used to compare whether the file1 has a higher priority than the file2
        //will return True if the file1 has higher priority than the file2
        bool compareFilePriority(string& file1, string& file2){
            int minsize = min(file1.length(), file2.length());

            for(int i=0; i<minsize; i++){
                if(file1[i] == file2[i])
                    continue;
                
                int prior1 = priority(file1[i]);
                int prior2 = priority(file2[i]);

                //if the priority value is equal then we will compare the ASCII value 
                if(prior1 == prior2)
                    return file1[i] > file2[i];
                else 
                    return prior1 > prior2;
            }
            return file1.length() > file2.length();
        }

        /*
        conditions for a valid filename:
        1) size should not be 0 or greater than 30
        2) the starting and the trailing letters should not be special(. or - or _)
        3) if priority of any character in the filename is -1, then it is invalid
        4) consecutive special characters are not allowed
        */

        //this function returns whether or not a filename is valid 
        bool validFileName(string filename){
            int namesize = filename.length();

            if (namesize == 0 || namesize > 30)
                return false;
            
            if(filename[0] == '-' || filename[0] == '_' || filename[0] == '.' || filename[namesize-1] == '-' || filename[namesize-1] == '_' || filename[namesize-1] == '.')
                return false;

            for(int i=0; i<filename.size(); i++){
                if(priority(filename[i]) == -1)
                    return false;
                
                if(i>0 && priority(filename[i]) == 3 && priority(filename[i-1]) == 3)
                    return false;
            }
            
            return true;
        }

        int getHeight(TreeNode* root){
            //edge case
            if (root == NULL)
                return 0;
            else
                return root->height;
        }


        //FOR UPDATING THE HEIGHT OF ANY NODE AFTER THE OPERTAION IS PERFORMED
        void updateHeight(TreeNode* root){
            if (root == NULL)
                return ;
            root->height = max(getHeight(root->left), getHeight(root->right)) + 1;
        }


        //return the balance factor of a node
        int getBalanceFactor(TreeNode* root){
            return getHeight(root->left) - getHeight(root->right);
        }


        //FOR FINDING THE INORDER PREDECESOR, TO BE USED WHEN WE ARE DELETING A NODE WITH 2 CHILDREN
        TreeNode* inorderPredecessor(TreeNode* root){
            //edge case
            if (root->left == NULL)
                return NULL;

            TreeNode* temp = root->left;
            while(temp->right != NULL){
                temp = temp->right;
            }

            return temp;
        }


        TreeNode* leftRotation(TreeNode* root){
            //edge case
            if(root == NULL || root->right == NULL)
                return root;

            TreeNode* new_root = root->right;
            TreeNode* temp = new_root->left;

            //rotation
            new_root->left = root;
            root->right = temp;

            //updating height of the root and the new_root 
            updateHeight(root);
            updateHeight(new_root);

            return new_root;
        }


        TreeNode* rightRotation(TreeNode* root){
            //edge case
            if(root == NULL || root->left == NULL)
                return root;

            TreeNode* new_root = root->left;
            TreeNode* temp = new_root->right;

            //rotation
            new_root->right = root;
            root->left = temp;

            //updating height of the root and the new_root 
            updateHeight(root);
            updateHeight(new_root);

            return new_root;
        }


        //4 TYPES OF ROTATIONS IN AVL TREE

        //LL ROTATION
        TreeNode* LLRotation(TreeNode* root){
            //right rotation at the root node
            return rightRotation(root);
        }

        //RR ROTATION
        TreeNode* RRRotation(TreeNode* root){
            //left rotation at the root node
            return leftRotation(root);
        }

        //LR ROTATION
        TreeNode* LRRotation(TreeNode* root){
            //left rotation at the left child
            //right rotation at the root 
            TreeNode* temp = leftRotation(root->left);
            root->left = temp;
            return rightRotation(root);
        }

        //RL ROTATION
        TreeNode* RLRotation(TreeNode* root){
            //right rotation at the right chidl
            //left rotation at the left child
            TreeNode* temp = rightRotation(root->right);
            root->right = temp;
            return leftRotation(root);
        }


        //FOR REBALANCING A NODE
        //just call this function after each insertion or deletion
        TreeNode* rebalance(TreeNode* root){
            int bf = getBalanceFactor(root);

            //the given node is already balanced
            if(bf == -1 || bf == 0 || bf == 1)
                return root;

            //the node is unbalance , we need to find the type of rotation to be performed
            //in this the parent becomes L (bcs the unbalance comes from the left side)
            if(bf > 1){
                int bf_child = getBalanceFactor(root->left);

                //the left child is also L (as the child is left heavy)
                if(bf_child == 0 || bf_child == 1){
                    cout<<"LL Rotation triggered at Filename -> "<<root->fname<<endl;
                    return LLRotation(root);
                }
                
                //the left child is R (as the child is right heavy)
                else{
                    cout<<"LR Rotation triggered at Filename -> "<<root->fname<<endl;
                    return LRRotation(root);
                }
                
            }

            //in this the parent becomes R (bcs the unbalance comes from the left side)
            else{
                int bf_child = getBalanceFactor(root->right);
                
                //the right child is also R (as the child is right heavy)
                if(bf_child == 0 || bf_child == -1){
                    cout<<"RR Rotation triggered at Filename -> "<<root->fname<<endl;
                    return RRRotation(root);
                }
                
                //the right child is L (as the child is left heavy)
                else{
                    cout<<"RL Rotation triggered at Filename -> "<<root->fname<<endl;
                    return RLRotation(root);
                }
            }
        }


        //FOR INSERTING A NEW NODE
        //INSERTION IN AVL IS JUST LIKE INSERTION IN BST 
        //THE ONLY DIFF IS THAT AFTER INSERTING , WHILE BACKTRACKING AT EACH NODE WE HAVE TO UPDATE THE HEIGHT, FIND THE BALANCE FACTOR
        //REBALANCE THE NODE USING ROTATION , IF IT IS UNBALANCED
        TreeNode* insertNodeHelper(TreeNode* root, int filesize, string filename){
            //base case
            if (root == NULL)
                return new TreeNode(filename, filesize);

            //if the priority of the filename is more than filename of the root , then insert at the right 
            if(compareFilePriority(filename, root->fname))
                root->right = insertNodeHelper(root->right, filesize, filename);

            else
                root->left = insertNodeHelper(root->left, filesize, filename);

            updateHeight(root);
            return rebalance(root);
        }

        void insertNode(int filesize, string filename){
            //the file name is invalid
            if(!validFileName(filename))
                cout<<"the file name "<<filename<<" is invalid thus it can't be inserted into the file managment system"<<endl;

            //the file is a duplicate 
            else if(searchNode(filename) != NULL)
                cout<<"the file name "<<filename<<" is already present thus it can't be inserted into the file managment system"<<endl;
                
            else{
                HEAD = insertNodeHelper(HEAD, filesize, filename);
                cout<<"node with filname -> "<<filename<<" inserted successfully"<<endl;
            }
        }


        // FOR DELETING A NODE
        TreeNode* deleteNodeHelper(TreeNode* root, string filename){
            //base case 
            if(root == NULL)
                return NULL;
            
            //finding the node which need to be deleted

            //the filename has less priority than the root file name 
            //thus search in the left subtree
            if(compareFilePriority(root->fname, filename))
                root->left = deleteNodeHelper(root->left, filename);

            //the filename has more priority than the root file name 
            //thus search in the right subtree
            else if(compareFilePriority(filename, root->fname))
                root->right = deleteNodeHelper(root->right, filename);

            //we have found the node which needs to be deleted
            else{
                //it has 0 children
                if(root->left == NULL && root->right == NULL){
                    delete root;
                    return NULL;
                }

                //it has 1 children
                //only right child
                else if(root->left == NULL){
                    TreeNode* temp = root->right;
                    delete root;
                    return temp;
                }
                //only left child
                else if(root->right == NULL){
                    TreeNode* temp = root->left;
                    delete root;
                    return temp;
                }

                //it has 2 children
                else{
                    //find the inorder predecessor/ inorder successor
                    //here i am going to use the inorder predecessor
                    TreeNode* inPre = inorderPredecessor(root);
                    root->fname = inPre->fname;
                    root->fsize = inPre->fsize;
                    root->left = deleteNodeHelper(root->left, inPre->fname);
                }
            }

            updateHeight(root);

            //if the height is updated then we need to check the balance factor 
            //and check whether the node is still balanced or do we need to rebalance it 
            return rebalance(root);
        }

        void deleteNode(string filename){
            if(searchNode(filename) != NULL){
                HEAD = deleteNodeHelper(HEAD, filename);
                cout<<"filename -> "<<filename<<" deleted successfully"<<endl;
            }
            else
                cout<<"filename -> "<<filename<<" not found in the file managment system ,deletion not performed"<<endl;
        }


        //RETURN THE DETAILS OF A NODE IF FOUND ELSE RETURN NULL
        TreeNode* searchNodeHelper(TreeNode* root, string filename){
            //base case
            if (root == NULL)
                return root;
            
            //if the priority of the filename is less than the root filename 
            //then search in the left subtree
            if(compareFilePriority(root->fname, filename)){
                return searchNodeHelper(root->left, filename);
            }
            //if the priority is more then search in the right subtree
            else if(compareFilePriority(filename, root->fname)){
                return searchNodeHelper(root->right, filename);
            }

            //there is a match 
            else
                return root;
        }


        TreeNode* searchNode(string filename){
            return searchNodeHelper(HEAD, filename);
        }


        //this function returns the filename with the lowest priority
        TreeNode* findMin(){
            TreeNode* root = HEAD;
            //edge case
            if(root == nullptr || root->left == nullptr)
                return root;
            
            TreeNode* temp = root->left;
            while(temp->left != NULL){
                temp = temp->left;
            }

            return temp;
        }


        //this fucntion returns the filename with the highest priority
        TreeNode* findMax(){
            TreeNode* root = HEAD;
            //edge case
            if(root == nullptr || root->right == nullptr)
                return root;
            
            TreeNode* temp = root->right;
            while(temp->right != NULL){
                temp = temp->right;
            }

            return temp;
        }


        //this function is used for the inorder display of the AVL tree
        void displayHelper(TreeNode* root){
            //base case
            if(root == NULL)
                return;

            displayHelper(root->left);
            cout<<"filename -> "<<root->fname<<" "<<"file size -> "<<root->fsize<<" balance factor -> "<<getBalanceFactor(root)<<endl;
            displayHelper(root->right);
        }

        void display(){
            displayHelper(HEAD);
        }


        void freeHeapMemory(TreeNode* root){
            //base case
            if (root == NULL)
                return;

            TreeNode* temp1 = root->left;
            TreeNode* temp2 = root->right;
            delete root;
            freeHeapMemory(temp1);
            freeHeapMemory(temp2);
        }


        //destructor
        ~FileManagmentSystem(){
            freeHeapMemory(HEAD);
        }

};

int main(){
    
    //TEST CASE 1

    FileManagmentSystem fs;
    cout << "TEST CASE 1\n";
    cout << "\nINSERTING FILES\n";
    fs.insertNode(120, "fileA");
    fs.insertNode(80,  "fileB");
    fs.insertNode(200, "fileC");
    fs.insertNode(50,  "fileD");
    fs.insertNode(90,  "fileE");

    cout << "\nINSERTING DUPLICATE FILE\n";
    fs.insertNode(150, "fileC");

    cout << "\nINSERTING INVALID FILES\n";
    fs.insertNode(40, ".badFile");
    fs.insertNode(60, "bad__file");

    cout << "\nSEARCH TEST\n";
    TreeNode* p1 = fs.searchNode("fileC");
    TreeNode* p2 = fs.searchNode("ghostFile");

    if (p1 != NULL) cout << "Found: " << p1->fname << " Size: " << p1->fsize << endl;
    else cout << "fileC not found\n";

    if (p2 != NULL) cout << "Found: " << p2->fname << " Size: " << p2->fsize << endl;
    else cout << "ghostFile not found\n";

    cout << "\nMIN / MAX\n";
    TreeNode* mn1 = fs.findMin();
    TreeNode* mx1 = fs.findMax();
    if (mn1 != NULL) cout << "Min File: " << mn1->fname << endl;
    if (mx1 != NULL) cout << "Max File: " << mx1->fname << endl;

    cout << "\nDELETE OPERATION\n";
    fs.deleteNode("fileD");

    cout << "\nTREE AFTER DELETION\n";
    fs.display();


    //TEST CASE 2

    FileManagmentSystem fs2;

    cout << "\n\nTEST CASE 2\n";

    cout << "\nINSERTING FILES (MIXED PRIORITY)\n";
    fs2.insertNode(100, "alpha");
    fs2.insertNode(200, "Alpha");
    fs2.insertNode(150, "alpha_1");
    fs2.insertNode(90,  "alpha-2");
    fs2.insertNode(60,  "alpha.3");
    fs2.insertNode(110, "beta1");
    fs2.insertNode(70,  "Beta_2");

    cout << "\nINSERTING INVALID FILES\n";
    fs2.insertNode(20, "_startBad");
    fs2.insertNode(30, "endBad_");
    fs2.insertNode(40, "double..dot");
    fs2.insertNode(50, "bad@name");

    cout << "\nSEARCH TEST\n";
    TreeNode* p3 = fs2.searchNode("alpha_1");
    TreeNode* p4 = fs2.searchNode("notPresent");

    if (p3 != NULL) cout << "Found: " << p3->fname << " Size: " << p3->fsize << endl;
    else cout << "alpha_1 not found\n";

    if (p4 != NULL) cout << "Found: " << p4->fname << " Size: " << p4->fsize << endl;
    else cout << "notPresent not found\n";

    cout << "\nMIN / MAX\n";
    TreeNode* mn2 = fs2.findMin();
    TreeNode* mx2 = fs2.findMax();
    if (mn2 != NULL) cout << "Min File: " << mn2->fname << endl;
    if (mx2 != NULL) cout << "Max File: " << mx2->fname << endl;

    cout << "\nDELETE TEST\n";
    fs2.deleteNode("alpha");      // existing
    fs2.deleteNode("notPresent"); // non-existing
    fs2.deleteNode("beta1");      // another existing

    cout << "\nTREE AFTER DELETIONS\n";
    fs2.display();

    return 0;
}