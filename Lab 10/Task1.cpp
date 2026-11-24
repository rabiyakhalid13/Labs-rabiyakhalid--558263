#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct Node{
    char ch;
    int freq;
    Node *left;
    Node *right;
    Node(char c,int f,Node*l=nullptr,Node*r=nullptr)
    :ch(c),freq(f),left(l),right(r){}
};

int findMinidx(vector<Node*>&nodes){
    int min=0;
    for(int i=0;i<nodes.size();i++){
        if(nodes[i]->freq<nodes[min]->freq){
            min=i;
        }
    }
    return min;
}

Node* buildTree(vector<Node*>&nodes){
    while(nodes.size()>1){
    int i=findMinidx(nodes);
    Node *left=nodes[i];
    nodes.erase(nodes.begin()+i);
    int j=findMinidx(nodes);
    Node *right=nodes[j];
    nodes.erase(nodes.begin()+j);
    nodes.push_back(new Node('\0',left->freq+right->freq,left,right));
    }
return nodes[0];
}
void preorder(Node*root,string current,vector<string>&ans){
    if(root==nullptr) return;
    if(root->left==nullptr && root->right==nullptr){
        ans.push_back(current);
        return;
    }
    preorder(root->left,current+'0',ans);
    preorder(root->right,current+'1',ans);
}



int main(){
    string s="abcdef";
    vector<int> f={5,9,12,13,16,45};
    int n=s.size();
    vector <Node*> nodes;
    for(int i=0;i<n;i++){
        nodes.push_back(new Node(s[i],f[i]));
    }
    Node*root=buildTree(nodes);
    vector<string> ans;
    if(n==1) ans.push_back("0");
    else preorder(root,"",ans);

    for(string c: ans) cout<<c<<" ";
    cout<<endl;

    return 0;

}