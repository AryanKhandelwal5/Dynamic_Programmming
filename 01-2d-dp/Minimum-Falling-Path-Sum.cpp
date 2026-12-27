class Solution {
public:
    // RECURSIVE - TLE 
    // f(i,j) -> min sum starting at i,j

    int f(int i,int j,vector<vector<int>>& matrix,int m,int n){
         //if(i>=m || j>=m) return 0;

         if(i==m-1) return matrix[i][j]; // last row 

         int down=INT_MAX,right=INT_MAX,left=INT_MAX;

         if(i+1<m) down = f(i+1,j,matrix,m,n);
         if(i+1<m && j+1<n) right = f(i+1,j+1,matrix,m,n);
         if(i+1<m && j-1>=0) left = f(i+1,j-1,matrix,m,n);

         return (matrix[i][j] + min( {down, right ,left} ));
    }

    int minFallingPathSum(vector<vector<int>>& matrix) {
        int m=matrix.size();
        int n = matrix[0].size();
        
        int minsum = f(0,0,matrix,m,n);
        for(int j=1;j<n;j++){
            minsum = min(minsum , f(0,j,matrix,m,n) );       
        }

        return minsum;
    }
};






class Solution {
public:
    // Memo - 
    // dp[i][j] -> min sum starting at i,j
    int f(int i,int j,vector<vector<int>>& matrix,int m,int n,vector<vector<int>>& dp){

         if(i==m-1) return dp[i][j] = matrix[i][j]; // last row

         if(dp[i][j]!= -100001 ) return dp[i][j];

         int down=INT_MAX,right=INT_MAX,left=INT_MAX;

         if(i+1<m) down = f(i+1,j,matrix,m,n,dp);
         if(i+1<m && j+1<n) right = f(i+1,j+1,matrix,m,n,dp);
         if(i+1<m && j-1>=0) left = f(i+1,j-1,matrix,m,n,dp);

         return dp[i][j] = (matrix[i][j] + min( {down, right ,left} ));
    }

    int minFallingPathSum(vector<vector<int>>& matrix) {
        int m=matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m , vector<int>(n,-100001)); // -1 mat krna TLE ayega 
        
        int minsum = f(0,0,matrix,m,n,dp);
        for(int j=1;j<n;j++){
            minsum = min(minsum , f(0,j,matrix,m,n,dp) );       
        }

        return minsum;
    }
};











class Solution {
public:
    // Tabulation - 
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int m=matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m , vector<int>(n, INT_MAX ));  // yaa fir 0 yaha pe INT_MAX useless h 
        
        for(int j=0;j<n;j++){
            dp[m-1][j] = matrix[m-1][j];  // base case 
        }

        for(int i=m-2;i>=0;i--){
            for(int j=n-1;j>=0;j--){
                  
                  int mini = dp[i+1][j];

                  if(j-1>=0) mini = min(mini , dp[i+1][j-1]);

                  if(j+1<n) mini = min(mini , dp[i+1][j+1]);

                  dp[i][j] = mini + matrix[i][j];
            }
        }

        int minsum = dp[0][0];
        for(int j=1;j<n;j++){
            minsum = min(minsum , dp[0][j]);
        }

        return minsum;   
    }
};












class Solution {
public:
    // Tabulation SPACE OPTIMIZED - 
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int m=matrix.size();
        int n = matrix[0].size();

        vector<int> nextrow(n,0);
        
        for(int j=0;j<n;j++){
            nextrow[j] = matrix[m-1][j];  // base case 
        }

        for(int i=m-2;i>=0;i--){
            vector<int> cur(n);

            for(int j=n-1;j>=0;j--){
                  
                  int mini = nextrow[j];

                  if(j-1>=0) mini = min(mini , nextrow[j-1]);

                  if(j+1<n) mini = min(mini , nextrow[j+1]);

                  cur[j] = mini + matrix[i][j];
            }

            nextrow = cur;
        }

        int minsum = nextrow[0];
        for(int j=1;j<n;j++){
            minsum = min(minsum , nextrow[j]);
        }

        return minsum;   
    }
};


