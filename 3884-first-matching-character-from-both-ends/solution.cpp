class Solution {
public:
    int firstMatchingIndex(string s) {
        int i=0;
        int n=s.size();
        while(i<=n-i-1){
            if(s[i]==s[n-i-1]) return i;
            i++;
        }
        return -1;
    }
};