#include <iostream>
#include <vector>
#include <stack>

using namespace std;

vector<int> nextGreaterElements(vector<int>& nums) {
    int n = nums.size();
    vector<int> result(n, -1);
    stack<int> st;
    
    vector<int> arr;
    for (int i = 0; i < n; i++) arr.push_back(nums[i]);
    for (int i = 0; i < n; i++) arr.push_back(nums[i]);

    for (int i = 0; i < arr.size(); i++) {

        while (!st.empty() && arr[st.top()] < arr[i]) {
            result[st.top()] = arr[i];
            st.pop();
        }

        if (i < n) {
            st.push(i);
        }
    }

    return result;
}


int main() {
    int n;
    cout << "Enter size: ";
    cin >> n;

    vector<int> nums(n);

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    vector<int> result = nextGreaterElements(nums);

    cout << "Next Greater Elements: ";
    for (int x : result) {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}