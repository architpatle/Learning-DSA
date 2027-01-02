#include<iostream>
#include<vector>
#include<unordered_map>
using namespace std;

vector<int> majorityElement(vector<int>& nums) {
    unordered_map<int,int> m;
    vector<int> ans;
    int n = nums.size();

    for(int i =0; i<nums.size(); i++){
        m[nums[i]]++;
    }

    for(auto it: m){
        if(it.second > n/3)
            ans.push_back(it.first);
    }
    
    return ans;
}

int main(){
    vector<int> nums = {3, 2, 3};

    return 0;
}