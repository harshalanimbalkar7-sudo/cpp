class Solution {
public:
    int largestElement(vector<int>& nums) {
int largest=nums[0];

for(int i=1;i<nums.size();i++){
    if(nums[i]>largest){
        largest=nums[i];
    }
}
return largest;
    }
};



class Solution {
public:
    int secondLargestElement(vector<int>& nums) {
        int largest = nums[0];
        int secondLargest = -1;

        for (int i = 1; i < nums.size(); i++) {

            if (nums[i] > largest) {
                secondLargest = largest;
                largest = nums[i];
            }
            else if (nums[i] < largest && nums[i] > secondLargest) {
                secondLargest = nums[i];
            }
        }

        return secondLargest;
    }
};


class Solution {
public:
    bool check(vector<int>& nums) {
        int count=0;
        int n=nums.size();
        for(int i=0; i<n;i++){
            if(nums[i]>nums[(i+1)%n]){
            count++;
        }
        if(count>1)
            return false;
        }
        return true;
    }
};

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();

        k = k % n;

        reverse(nums.begin(), nums.end());

        reverse(nums.begin(), nums.begin() + k);

        reverse(nums.begin() + k, nums.end());
    }
};



class Solution {
public:
    int linearSearch(vector<int>& nums, int target) {
for (int i = 0; i < nums.size(); i++) {

            if (nums[i] == target) {
                return i;
            }
        }

        return -1;
    }
};


class Solution {
public:
    int maxLen(vector<int>& arr) {

        unordered_map<int, int> mp;

        int sum = 0;
        int maxi = 0;

        for (int i = 0; i < arr.size(); i++) {

            sum += arr[i];

            if (sum == 0)
                maxi = i + 1;

            if (mp.find(sum) != mp.end()) {
                maxi = max(maxi, i - mp[sum]);
            }
            else {
                mp[sum] = i;
            }
        }

        return maxi;
    }
};


class Solution {
public:
    int subarraysXor(vector<int> &nums, int k) {

        unordered_map<int, int> mp;
        int xr = 0;
        int cnt = 0;

        mp[0] = 1;

        for (int i = 0; i < nums.size(); i++) {

            xr = xr ^ nums[i];

            int x = xr ^ k;

            if (mp.find(x) != mp.end())
                cnt += mp[x];

            mp[xr]++;
        }

        return cnt;
    }
};


class Solution {
public:
    vector<int> findMissingRepeatingNumbers(vector<int>& nums) {

        long long n = nums.size();

        long long sum = 0;
        long long sqSum = 0;

        for (int x : nums) {
            sum += x;
            sqSum += 1LL * x * x;
        }

        long long expectedSum = n * (n + 1) / 2;
        long long expectedSqSum = n * (n + 1) * (2 * n + 1) / 6;

        // A - B
        long long diff = sum - expectedSum;

        // A² - B²
        long long sqDiff = sqSum - expectedSqSum;

        // (A-B)(A+B)
        long long sumAB = sqDiff / diff;

        long long A = (diff + sumAB) / 2;
        long long B = sumAB - A;

        return {(int)A, (int)B};
    }
};


class Solution {
public:

    long long merge(vector<int>& nums, int low, int mid, int high) {

        vector<int> temp;
        int i = low;
        int j = mid + 1;
        long long cnt = 0;

        while (i <= mid && j <= high) {

            if (nums[i] <= nums[j]) {
                temp.push_back(nums[i]);
                i++;
            }
            else {
                temp.push_back(nums[j]);
                cnt += mid - i + 1;
                j++;
            }
        }

        while (i <= mid) {
            temp.push_back(nums[i]);
            i++;
        }

        while (j <= high) {
            temp.push_back(nums[j]);
            j++;
        }

        for (int k = low; k <= high; k++)
            nums[k] = temp[k - low];

        return cnt;
    }

    long long mergeSort(vector<int>& nums, int low, int high) {

        if (low >= high)
            return 0;

        int mid = low + (high - low) / 2;

        long long cnt = 0;

        cnt += mergeSort(nums, low, mid);
        cnt += mergeSort(nums, mid + 1, high);

        cnt += merge(nums, low, mid, high);

        return cnt;
    }

    long long numberOfInversions(vector<int>& nums) {

        return mergeSort(nums, 0, nums.size() - 1);
    }
};


17/10/26
#include <iostream>
#include <vector>
using namespace std;

int largestElement(vector<int>& arr) {
    int largest = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }

    return largest;
}

int main() {
    vector<int> arr = {3, 2, 8, 5, 1};

    cout << largestElement(arr);
    return 0;
}

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int secondLargest(vector<int>& arr) {
    int largest = INT_MIN;
    int second = INT_MIN;

    for (int x : arr) {
        if (x > largest) {
            second = largest;
            largest = x;
        }
        else if (x < largest && x > second) {
            second = x;
        }
    }

    return second == INT_MIN ? -1 : second;
}

int main() {
    vector<int> arr = {12, 35, 1, 10, 34, 1};

    cout << secondLargest(arr);
    return 0;
}

#include <iostream>
#include <vector>
using namespace std;

bool isSorted(vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }

    return true;
}

int main() {
    vector<int> arr = {1, 2, 2, 4, 5};

    cout << (isSorted(arr) ? "true" : "false");
    return 0;
}


#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& arr, int target) {
    unordered_map<int, int> mp;

    for (int i = 0; i < arr.size(); i++) {
        int need = target - arr[i];

        if (mp.find(need) != mp.end()) {
            return {mp[need], i};
        }

        mp[arr[i]] = i;
    }

    return {};
}

int main() {
    vector<int> arr = {2, 7, 11, 15};
    int target = 9;

    vector<int> ans = twoSum(arr, target);

    cout << "[" << ans[0] << ", " << ans[1] << "]";
    return 0;
}



#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxSubArray(vector<int>& arr) {
    int currentSum = arr[0];
    int maxSum = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        currentSum = max(arr[i], currentSum + arr[i]);
        maxSum = max(maxSum, currentSum);
    }

    return maxSum;
}

int main() {
    vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};

    cout << maxSubArray(arr);
    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

int largestElement(vector<int>& arr) {
    int largest = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > largest) {
            largest = arr[i];
        }
    }

    return largest;
}

int main() {
    vector<int> arr = {3, 2, 8, 5, 1};

    cout << largestElement(arr);
    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

bool isSorted(vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }

    return true;
}

int main() {
    vector<int> arr = {1, 2, 2, 4, 5};

    cout << (isSorted(arr) ? "true" : "false");
    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

int majorityElement(vector<int>& arr) {
    int candidate = 0;
    int count = 0;

    for (int x : arr) {
        if (count == 0) {
            candidate = x;
        }

        if (x == candidate) {
            count++;
        } else {
            count--;
        }
    }

    return candidate;
}

int main() {
    vector<int> arr = {2, 2, 1, 1, 1, 2, 2};

    cout << majorityElement(arr);
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxProfit(vector<int>& prices) {
    int minPrice = prices[0];
    int profit = 0;

    for (int i = 1; i < prices.size(); i++) {
        profit = max(profit, prices[i] - minPrice);
        minPrice = min(minPrice, prices[i]);
    }

    return profit;
}

int main() {
    vector<int> prices = {7, 1, 5, 3, 6, 4};

    cout << maxProfit(prices);
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxSubArray(vector<int>& arr) {
    int currentSum = arr[0];
    int maxSum = arr[0];

    for (int i = 1; i < arr.size(); i++) {
        currentSum = max(arr[i], currentSum + arr[i]);
        maxSum = max(maxSum, currentSum);
    }

    return maxSum;
}

int main() {
    vector<int> arr = {-2, 1, -3, 4, -1, 2, 1, -5, 4};

    cout << maxSubArray(arr);
    return 0;
}


#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& arr, int target) {
    unordered_map<int, int> mp;

    for (int i = 0; i < arr.size(); i++) {
        int need = target - arr[i];

        if (mp.find(need) != mp.end()) {
            return {mp[need], i};
        }

        mp[arr[i]] = i;
    }

    return {};
}

int main() {
    vector<int> arr = {2, 7, 11, 15};
    int target = 9;

    vector<int> ans = twoSum(arr, target);

    cout << "[" << ans[0] << ", " << ans[1] << "]";
    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

void leftRotate(vector<int>& arr) {
    int n = arr.size();

    if (n <= 1) return;

    int first = arr[0];

    for (int i = 1; i < n; i++) {
        arr[i - 1] = arr[i];
    }

    arr[n - 1] = first;
}

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};

    leftRotate(arr);

    for (int x : arr) {
        cout << x << " ";
    }

    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void moveZeroes(vector<int>& arr) {
    int j = 0;

    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] != 0) {
            swap(arr[i], arr[j]);
            j++;
        }
    }
}

int main() {
    vector<int> arr = {0, 1, 0, 3, 12};

    moveZeroes(arr);

    for (int x : arr) {
        cout << x << " ";
    }

    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

int removeDuplicates(vector<int>& arr) {
    if (arr.empty()) return 0;

    int j = 0;

    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] != arr[j]) {
            j++;
            arr[j] = arr[i];
        }
    }

    return j + 1;
}

int main() {
    vector<int> arr = {1, 1, 2, 2, 3};

    int k = removeDuplicates(arr);

    cout << "Unique count: " << k << "\n";
    cout << "Unique elements: ";

    for (int i = 0; i < k; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

int missingNumber(vector<int>& nums) {
    int n = nums.size();
    int x = n;

    for (int i = 0; i < n; i++) {
        x ^= i ^ nums[i];
    }

    return x;
}

int main() {
    vector<int> nums = {3, 0, 1};

    cout << missingNumber(nums);
    return 0;
}


#include <iostream>
#include <vector>
using namespace std;

int singleNumber(vector<int>& nums) {
    int ans = 0;

    for (int x : nums) {
        ans ^= x;
    }

    return ans;
}

int main() {
    vector<int> nums = {4, 1, 2, 1, 2};

    cout << singleNumber(nums);
    return 0;
}

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int longestSubarray(vector<int>& arr, int k) {
    unordered_map<long long, int> mp;

    long long prefixSum = 0;
    int maxLength = 0;

    for (int i = 0; i < arr.size(); i++) {
        prefixSum += arr[i];

        // Subarray from index 0
        if (prefixSum == k) {
            maxLength = i + 1;
        }

        // Find earlier prefix sum
        long long need = prefixSum - k;

        if (mp.find(need) != mp.end()) {
            int length = i - mp[need];
            maxLength = max(maxLength, length);
        }

        // Store only the first occurrence
        if (mp.find(prefixSum) == mp.end()) {
            mp[prefixSum] = i;
        }
    }

    return maxLength;
}

int main() {
    vector<int> arr = {10, 5, 2, 7, 1, 9};
    int k = 15;

    cout << longestSubarray(arr, k);
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> leaders(vector<int>& arr) {
    int n = arr.size();

    vector<int> ans;
    int maxi = arr[n - 1];

    ans.push_back(maxi);

    for (int i = n - 2; i >= 0; i--) {
        if (arr[i] >= maxi) {
            ans.push_back(arr[i]);
            maxi = arr[i];
        }
    }

    reverse(ans.begin(), ans.end());

    return ans;
}

int main() {
    vector<int> arr = {10, 22, 12, 3, 0, 6};

    vector<int> ans = leaders(arr);

    for (int x : ans) {
        cout << x << " ";
    }

    return 0;
}

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int longestConsecutive(vector<int>& nums) {
    unordered_set<int> st(nums.begin(), nums.end());

    int longest = 0;

    for (int x : st) {
        // Start only at the beginning of a sequence
        if (st.find(x - 1) == st.end()) {
            int current = x;
            int count = 1;

            while (st.find(current + 1) != st.end()) {
                current++;
                count++;
            }

            longest = max(longest, count);
        }
    }

    return longest;
}

int main() {
    vector<int> nums = {100, 4, 200, 1, 3, 2};

    cout << longestConsecutive(nums);
    return 0;
}

#include <iostream>
#include <vector>
using namespace std;

vector<int> findUnion(vector<int>& a, vector<int>& b) {
    int i = 0, j = 0;
    vector<int> ans;

    while (i < a.size() && j < b.size()) {
        int value;

        if (a[i] < b[j]) {
            value = a[i++];
        }
        else if (b[j] < a[i]) {
            value = b[j++];
        }
        else {
            value = a[i];
            i++;
            j++;
        }

        if (ans.empty() || ans.back() != value) {
            ans.push_back(value);
        }
    }

    while (i < a.size()) {
        if (ans.empty() || ans.back() != a[i]) {
            ans.push_back(a[i]);
        }
        i++;
    }

    while (j < b.size()) {
        if (ans.empty() || ans.back() != b[j]) {
            ans.push_back(b[j]);
        }
        j++;
    }

    return ans;
}

int main() {
    vector<int> a = {1, 2, 2, 3, 4};
    vector<int> b = {2, 3, 4, 4, 5};

    vector<int> ans = findUnion(a, b);

    for (int x : ans) {
        cout << x << " ";
    }

    return 0;
}