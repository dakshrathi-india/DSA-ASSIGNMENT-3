#include <string>
#include <iostream>
#include <stack>
#include <map>
#include <utility>
#include <cctype>
#include <vector>

using namespace std;

/*
    Binary Expression Tree with Auto-Detection
    POLICY FOR VALID EXPRESSION:
    1) Valid operators  -> +, -, *, /
    2) Valid operands   -> single-letter variable OR single digit
    (if multi digit (eg 18) is passed then it will be taken as 2 difgits 1 and 8)
    3) Spaces are allowed
    4) Parentheses allowed (number of '(' equal to number of ')')
    5) Number of operators must be exactly one less than number of operands
    6) size of expression > 0
*/


/*
    WORKFLOW ->
    1) take a input expression
    2) check whether the exp is valid 
    3) if it is valid, find its type(in/pre/post/unrecognized)
    4) if the type if inorder, convert into postorder
    5) construct the expression tree either by using the preorder expression or the  inorder expression
*/

class TreeNode{
    public:
        char value;     //used to store either one operator or one operand
        TreeNode* left;
        TreeNode* right;

        //parameterised constructor
        TreeNode(char value){
            this->value = value;
            left = nullptr;
            right = nullptr;
        }
};

class ExpressionTree{
    private:
        TreeNode* HEAD ;

        bool isOperator(char c){
            return (c == '+' || c == '-' || c == '*' || c == '/');
        }
        

        //only single digit or single letter variable is allowed
        bool isOperand(char c){
            return isalnum(c);
        }


        //used to find the precedence of operator
        int precedenceOp(char c){
            //lower precedence
            if (c == '+' || c == '-')
                return 1;

            //higher precedence
            if (c == '*' || c == '/')
                return 2;
            

            //invalid opertaor    
            return -1;
        }


        //this function is used to rempove spaces from the input expression
        void removeSpace(string& input){
            string ans;
            for(int i=0; i<input.length(); i++){
                if (input[i] != ' ')
                    ans += input[i];
            }

            input = ans;
        }


        //check whether the given string is a infix expression
        bool validInfixExp(string input){
            int balance = 0;

            //operator can't come in the start or at the end 
            if (isOperator(input[0]) || isOperator(input.back()))
                return false;

            for (int i = 0; i < input.size(); i++)
            {
                char c = input[i];

                //invalid character present in the validInfixExp
                if (!isOperand(c) && !isOperator(c) && c != '(' && c != ')')
                    return false;

                if (c == '(')
                {
                    balance++;
                    if (i + 1 < input.size() && isOperator(input[i + 1]))
                        return false;
                }
                else if (c == ')')
                {
                    balance--;
                    if (balance < 0)
                        return false;

                    if (i > 0 && isOperator(input[i - 1]))
                        return false;
                }

                if(i>0){
                    //2 operand can't come together
                    if (isOperand(c) && isOperand(input[i - 1]))
                        return false;
                    
                    //2 operator can't come together
                    if (isOperator(c) && isOperator(input[i - 1]))
                        return false;
                    
                    //operand can't come before the '('
                    if (isOperand(input[i - 1]) && c == '(')
                        return false;
                    
                    //operand can't come after the ')'
                    if (input[i - 1] == ')' && isOperand(c))
                        return false;
                }
            }

            return balance == 0;
                    
        }


        //check whether the given string is a postfix expression
        bool validPostfixExp(string input){
            int count = 0;

            for(int i=0; i<input.size(); i++){
                if(isOperand(input[i]))
                    count += 1;

                else if(isOperator(input[i])){
                    if(count >= 2)
                        count -= 1;
                    else 
                        return false;
                }
                
                //input[i] == '(" OR input[i] == ')"
                else    
                    return false;

            }

            if(count == 1)
                return true;
            else
                return false;
        }


        //check whether the given string is a prefix expression
        bool validPrefixExp(string input){
            int count = 0;

            for(int i=input.size()-1; i>=0 ; i++){
                if(isOperand(input[i]))
                    count += 1;

                else if(isOperator(input[i])){
                    if(count >= 2)
                        count -= 1;
                    else 
                        return false;
                }

                //input[i] == '(" OR input[i] == ')"
                else    
                    return false;

            }

            if(count == 1)
                return true;
            else
                return false;
        }

        //  FOR CONSTRUCTING THE BINARY EXPRESSION TREE WE NEED TO HAVE THE POSTFIX/PREFIX OF THE GIVEN EXPRESSION

        string infixToPostFixExp(string input){
            stack<char> s;
            string postfix = "";

            for(int i = 0; i < input.length(); i++){
                if(isOperand(input[i])){
                    postfix += input[i];
                }
                else if(input[i] == '('){
                    s.push(input[i]);
                }
                else if(input[i] == ')'){
                    while(!s.empty() && s.top() != '('){
                        postfix += s.top();
                        s.pop();
                    }

                    if(!s.empty())
                        s.pop();
                }
                else if(isOperator(input[i])){
                    while(!s.empty() && s.top() != '(' &&
                        precedenceOp(s.top()) >= precedenceOp(input[i])){
                        postfix += s.top();
                        s.pop();
                    }
                    s.push(input[i]);
                }
            }

            while(!s.empty()){
                if(s.top() != '(')
                    postfix += s.top();
                s.pop();
            }

            return postfix;
        }


        void buildTreeFromPostFixExp(string input){
            stack<TreeNode*> s;

            for(int i=0; i<input.length(); i++){
                if(isOperand(input[i])){
                    s.push(new TreeNode(input[i]));
                }

                else{
                    TreeNode* right_child = s.top();
                    s.pop();
                    TreeNode* left_child = s.top();
                    s.pop();

                    TreeNode* temp = new TreeNode(input[i]);
                    temp->left = left_child;
                    temp->right = right_child;

                    s.push(temp);
                }
            }

            HEAD = s.top();
            s.pop();
        }


        void buildTreeFromPreFixExp(string input){
            stack<TreeNode*> s;

            for(int i=input.length()-1; i>= 0; i++){
                if(isOperand(input[i])){
                    s.push(new TreeNode(input[i]));
                }

                else{
                    TreeNode* left_child = s.top();
                    s.pop();
                    TreeNode* right_child = s.top();
                    s.pop();

                    TreeNode* temp = new TreeNode(input[i]);
                    temp->left = left_child;
                    temp->right = right_child;

                    s.push(temp);
                }
            }

            HEAD = s.top();
            s.pop();
        }


        double evaluateExpressionTreeHelper(TreeNode* root, map<char, double>& variableValueMap, bool& flag){
            //base case
            if(root->left == nullptr && root->right == nullptr){
                if(isdigit(root->value)){
                    flag = true;
                    return root->value - '0' ;      //to convert the ASCII CODE into the real numeric value
                }  
                else{
                    if(variableValueMap.find(root->value) == variableValueMap.end()){
                        cout<<"the value of the variable "<<root->value<<" has not been defined in the given map "<<endl;
                        flag = false;
                        return 0;
                    }
                    else
                        return variableValueMap[root->value];
                    
                }
            }
            double left_val = evaluateExpressionTreeHelper(root->left, variableValueMap, flag);
            if(flag == false)
                return 0.0;
            
            double right_val = evaluateExpressionTreeHelper(root->right, variableValueMap, flag);
            if(flag == false)
                return 0.0;

            if(root->value == '+')
                return left_val+right_val;

            else if(root->value == '-')
                return left_val - right_val;

            else if(root->value == '*')
                return left_val*right_val;

            //this is the division
            else{
                if(right_val == 0){
                    cout<<"DIVISION BY ZERO ERROR OCCURED "<<endl;
                    flag = false;
                    return 0.0;
                }
                else    
                    return left_val/right_val;
            }
            
        }


        void preorderTraversalHelper(TreeNode* root, string& ans){
            //base case
            if (root == nullptr)
                return;
            
            //node value
            ans += root->value;
            //left call
            preorderTraversalHelper(root->left, ans);
            //right call
            preorderTraversalHelper(root->right, ans);
        }


        void inorderTraversalHelper(TreeNode* root, string& ans){
            //base case
            if (root == nullptr)
                return;
            
            if(root->left != nullptr)
                ans += '(';

            //left call
            inorderTraversalHelper(root->left, ans);

            //node value 
            ans += root->value;

            //right call
            inorderTraversalHelper(root->right, ans);

            if(root->right != nullptr)
                ans += ')';
        }


        void postorderTraversalHelper(TreeNode* root, string& ans){
            //base case
            if (root == nullptr)
                return;
            
            //left call
            postorderTraversalHelper(root->left, ans);
            //right call
            postorderTraversalHelper(root->right, ans);
            //node value
            ans += root->value;
        }


        void countInternalNode(TreeNode* root, int& count){
            //base case
            if(root == nullptr)
                return;

            if(root->left != nullptr || root->right != nullptr)
                count++;

            //left side
            countInternalNode(root->left, count);
            //right side
            countInternalNode(root->right, count);
        }


        void countLeafNode(TreeNode* root, int& count){
            //base case
            if(root == nullptr)
                return;
            if(root->left == nullptr && root->right == nullptr){
                count++;
                return;
            }

            //left side
            countLeafNode(root->left, count);
            //right side
            countLeafNode(root->right, count);
        }


        void freeHeapMemory(TreeNode* root){
            //base case
            if (root == nullptr)
                return;

            freeHeapMemory(root->left);
            freeHeapMemory(root->right);
            delete root;
        }


    public:

        //default constructor
        ExpressionTree(){
            HEAD = nullptr;
        }

        bool validateExpression(string& input){
            removeSpace(input);

            int num_operator = 0;
            int num_operand = 0;
            int error = 0;

            for(int i=0; i<input.length(); i++){
                char c = input[i];

                if(isOperand(c))
                    num_operand++;
                
                else if(isOperator(c))
                    num_operator++;
                
                else if(c == '(')
                    error += 1;
                
                else if(c == ')')
                    error -= 1;

                else{
                    cout<<"some other character encountered which is not a part of the valid character list"<<endl;
                    return false;
                }
            }

            if(error == 0 && (num_operand - num_operator == 1))
                return true;
            
            if(error != 0){
                cout<<"the expression doesn't have balanced paranthesis "<<endl;
            }

            if(num_operand- num_operator != 1){
                cout<<"in the expression number of operand - number of operator is not equal to 1"<<endl;
            }

            return false;
        }


        string detectFormat(string input){
            if(validateExpression(input)){

                bool infix = validInfixExp(input);
                bool prefix = validPrefixExp(input);
                bool postfix = validPostfixExp(input);

                if(infix && !prefix && !postfix)
                    return "INFIX EXPRESSION";
                if(prefix && !infix && !postfix)
                    return "PREFIX EXPRESSION";
                if(postfix && !prefix && !infix)
                    return "POSTFIX EXPRESSION";
                
                return "UNRECOGNIZED EXPRESSION";

            }

            else{
                cout<<"the expression "<<input<<" is not valid"<<endl;
                return "INVALID EXPRESSION";
            }
        }


        void buildTree(string& input){
            if (validateExpression(input)){
                string format = detectFormat(input);

                if(format == "INFIX EXPRESSION"){
                    string postfix_format = infixToPostFixExp(input);
                    buildTreeFromPostFixExp(postfix_format);
                }

                else if(format == "PREFIX EXPRESSION"){
                    buildTreeFromPreFixExp(input);
                }

                else if(format == "POSTFIX EXPRESSION"){
                    buildTreeFromPostFixExp(input);
                }

                else
                    cout<<"the expression -> "<<input<<" is having a unrecognized format, thus it can't be used for building a tree "<<endl; 
            
            }
            else
                cout<<"the expression -> "<<input<<" is not valid as per our rule, thus it can't be used for building a tree "<<endl; 

        }
        

        pair<double,bool> evaluate(map<char, double>& variableValueMap){
            //edge case 
            bool flag = true;
            if(HEAD == nullptr){
                cout<<"the expression tree is empty"<<endl;
                return make_pair(0.0, false);
            }

            double ans = evaluateExpressionTreeHelper(HEAD, variableValueMap, flag);
            return make_pair(ans, flag);
        }


        //preorder traversal of the expression tree will give you prefix representation of the expression
        string toPrefix(){
            string ans;
            preorderTraversalHelper(HEAD, ans);
            return ans;
        }


        //inorder traversal of the expression tree will give you inorder representation of the expression
        string toInfix(){
            string ans;
            inorderTraversalHelper(HEAD, ans);
            return ans;
        }


        //postorder traversal of the expression tree will give you postorder representation of the expression
        string toPostfix(){
            string ans;
            postorderTraversalHelper(HEAD, ans);
            return ans;
        }
        
        
        vector<int> countNodes(){
            int count_internal = 0;
            countInternalNode(HEAD, count_internal);
            int count_leaf = 0;
            countLeafNode(HEAD, count_leaf);
            int count_total = count_leaf + count_internal;

            cout<<"number of internal nodes -> "<<count_internal<<endl;
            cout<<"number of leaf nodes -> "<<count_leaf<<endl;
            cout<<"number of total nodes -> "<<count_total<<endl;

            vector<int> ans ;
            ans.push_back(count_total);
            ans.push_back(count_internal);
            ans.push_back(count_leaf);

            return ans;
        }


        //destructor
        ~ExpressionTree(){
            freeHeapMemory(HEAD);
        }
};

int main(){

    // ------------------------------------------------------------
    cout << "\n\nTEST CASE 1\n";
    ExpressionTree tree1;

    string expr1 = "a2+b*";
    cout << "\nTesting Expression: " << expr1 << endl;

    cout << "\nEXPRESSION VALIDATION\n";
    if (!tree1.validateExpression(expr1))
    {
        cout << "Expression is INVALID\n";
    }
    else
        cout << "Expression is VALID\n";

    cout << "\nFORMAT DETECTION\n";
    string format1 = tree1.detectFormat(expr1);
    cout << "Detected Format: " << format1 << endl;

    cout << "\nBUILDING TREE\n";
    tree1.buildTree(expr1);

    cout << "\nREPRESENTATIONS\n";
    cout << "Infix   : " << tree1.toInfix() << endl;
    cout << "Prefix  : " << tree1.toPrefix() << endl;
    cout << "Postfix : " << tree1.toPostfix() << endl;

    cout << "\nEVALUATION\n";
    map<char, double> varMap1;
    varMap1['a'] = 7;
    varMap1['b'] = 4;

    pair<double, bool> result1 = tree1.evaluate(varMap1);
    if (result1.second)
        cout << "Evaluated Result: " << result1.first << endl;

    cout << "\nNODE COUNTS\n";
    vector<int> counts1 = tree1.countNodes();
    cout << "Total Nodes   : " << counts1[0] << endl;
    cout << "Internal Nodes: " << counts1[1] << endl;
    cout << "Leaf Nodes    : " << counts1[2] << endl;

    //----------------------------------------------------------------

    cout << "\n\nTEST CASE 2\n";
    ExpressionTree tree2;

    string expr2 = "(a+3)*(b-1)";
    cout << "\nTesting Expression: " << expr2 << endl;

    cout << "\nEXPRESSION VALIDATION\n";
    if (!tree2.validateExpression(expr2))
    {
        cout << "Expression is INVALID\n";
    }
    else
        cout << "Expression is VALID\n";

    cout << "\nFORMAT DETECTION\n";
    string format2 = tree2.detectFormat(expr2);
    cout << "Detected Format: " << format2 << endl;

    cout << "\nBUILDING TREE\n";
    tree2.buildTree(expr2);

    cout << "\nREPRESENTATIONS\n";
    cout << "Infix   : " << tree2.toInfix() << endl;
    cout << "Prefix  : " << tree2.toPrefix() << endl;
    cout << "Postfix : " << tree2.toPostfix() << endl;

    cout << "\nEVALUATION\n";
    map<char, double> varMap2;
    varMap2['a'] = 5;
    varMap2['b'] = 9;

    pair<double, bool> result2 = tree2.evaluate(varMap2);
    if (result2.second)
        cout << "Evaluated Result: " << result2.first << endl;

    cout << "\nNODE COUNTS\n";
    vector<int> counts2 = tree2.countNodes();
    cout << "Total Nodes   : " << counts2[0] << endl;
    cout << "Internal Nodes: " << counts2[1] << endl;
    cout << "Leaf Nodes    : " << counts2[2] << endl;

    //----------------------------------------------------------------

    cout << "\n\nTEST CASE 3\n";
    ExpressionTree tree3;

    string expr3 = "9a-b+";
    cout << "\nTesting Expression: " << expr3 << endl;

    cout << "\nEXPRESSION VALIDATION\n";
    if (!tree3.validateExpression(expr3))
    {
        cout << "Expression is INVALID\n";
    }
    else
        cout << "Expression is VALID\n";

    cout << "\nFORMAT DETECTION\n";
    string format3 = tree3.detectFormat(expr3);
    cout << "Detected Format: " << format3 << endl;

    cout << "\nBUILDING TREE\n";
    tree3.buildTree(expr3);

    cout << "\nREPRESENTATIONS\n";
    cout << "Infix   : " << tree3.toInfix() << endl;
    cout << "Prefix  : " << tree3.toPrefix() << endl;
    cout << "Postfix : " << tree3.toPostfix() << endl;

    cout << "\nEVALUATION\n";
    map<char, double> varMap3;
    varMap3['a'] = 6;
    varMap3['b'] = 2;

    pair<double, bool> result3 = tree3.evaluate(varMap3);
    if (result3.second)
        cout << "Evaluated Result: " << result3.first << endl;

    cout << "\nNODE COUNTS\n";
    vector<int> counts3 = tree3.countNodes();
    cout << "Total Nodes   : " << counts3[0] << endl;
    cout << "Internal Nodes: " << counts3[1] << endl;
    cout << "Leaf Nodes    : " << counts3[2] << endl;

    //-------------------------------------------------------------------

    cout << "\n\nTEST CASE 4\n";
    ExpressionTree tree4;

    string expr4 = "(7-a)+(b*2)";
    cout << "\nTesting Expression: " << expr4 << endl;

    cout << "\nEXPRESSION VALIDATION\n";
    if (!tree4.validateExpression(expr4))
    {
        cout << "Expression is INVALID\n";
    }
    else
        cout << "Expression is VALID\n";

    cout << "\nFORMAT DETECTION\n";
    string format4 = tree4.detectFormat(expr4);
    cout << "Detected Format: " << format4 << endl;

    cout << "\nBUILDING TREE\n";
    tree4.buildTree(expr4);

    cout << "\nREPRESENTATIONS\n";
    cout << "Infix   : " << tree4.toInfix() << endl;
    cout << "Prefix  : " << tree4.toPrefix() << endl;
    cout << "Postfix : " << tree4.toPostfix() << endl;

    cout << "\nEVALUATION\n";
    map<char, double> varMap4;
    varMap4['a'] = 4;
    varMap4['b'] = 5;

    pair<double, bool> result4 = tree4.evaluate(varMap4);
    if (result4.second)
        cout << "Evaluated Result: " << result4.first << endl;

    cout << "\nNODE COUNTS\n";
    vector<int> counts4 = tree4.countNodes();
    cout << "Total Nodes   : " << counts4[0] << endl;
    cout << "Internal Nodes: " << counts4[1] << endl;
    cout << "Leaf Nodes    : " << counts4[2] << endl;


    return 0;
}