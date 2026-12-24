class Solution {
public:
    // Recursion - 
    // f(i,j) -> no of paths from (i,j) to (m-1,n-1)
    int f(int i,int j , int m , int n){ 

        if(i>=m || j>=n) return 0;

        if( i==(m-1) && j==(n-1) ) return 1; 

        return f(i+1,j ,m,n) + f(i,j+1 ,m,n);
    }

    int uniquePaths(int m, int n) {
        return f(0,0 , m , n); // no of paths from (0,0) to (m-1,n-1)
    }
};





class Solution {
public:
    // Memo , Overlapping Subproblem - fill dp table with -1 
    // dp[i][j] -> no of paths from (i,j) to (m-1,n-1)
    // TC = O(MN) = SC 
    int f(int i,int j , int m , int n , vector<vector<int>> &dp){ 
        if(i>=m || j>=n) return 0;

        if( i==(m-1) && j==(n-1) ) return dp[i][j]=1; 

        if(dp[i][j]!=-1) return dp[i][j];

        return dp[i][j] = f(i+1,j ,m,n,dp) + f(i,j+1 ,m,n,dp);
    }

    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m , vector<int>(n,-1));
        return f(0,0 , m , n,dp); // no of paths from (0,0) to (m-1,n-1)
    }
};







class Solution {
public:
    // Tabulation -> To remove recursion stack space , fill dp table with 0 
    // dp[i][j] -> no of paths from (i,j) to (m-1,n-1)
    // TC = O(MN) = SC 

    int uniquePaths(int m, int n) {

        vector<vector<int>> dp(m , vector<int>(n, 0));

        dp[m-1][n-1]=1;

        for(int i=m-1;i>=0;i--){
            for(int j=n-1;j>=0;j--){
                
                if(i+1<m) dp[i][j] += dp[i+1][j];
                if(j+1<n) dp[i][j] += dp[i][j+1];
            }
        }

        return dp[0][0];
    }
}; 

