// VERY NICE QUESTION -

class Solution {
public:
    // RECURSIVE - TLE 
    // f(i,j1,j2) -> max cherrys from ith row robot 1 at j1 robot 2 at j2 - 

    int f(int i , int j1 , int j2 , vector<vector<int>>& grid){
        
        if(i<0 || i>=grid.size() || j1<0 || j1>=grid[0].size() || j2<0 || j2>=grid[0].size()) return 0; // OUT OF BOUNDS 

        if(i==grid.size()-1){  // LAST ROW 
            if(j1==j2) return grid[i][j1];
            else return grid[i][j1] + grid[i][j2];
        }
        
        int mc=0;
          
        mc = max(mc , f(i+1,j1-1,j2-1,grid));
        mc = max(mc , f(i+1,j1-1,j2,grid));
        mc = max(mc , f(i+1,j1-1,j2+1,grid));

        mc = max(mc , f(i+1,j1,j2-1,grid));
        mc = max(mc , f(i+1,j1,j2,grid));
        mc = max(mc , f(i+1,j1,j2+1,grid));

        mc = max(mc , f(i+1,j1+1,j2-1,grid));
        mc = max(mc , f(i+1,j1+1,j2,grid));
        mc = max(mc , f(i+1,j1+1,j2+1,grid));
        
        if(j1==j2){
            return grid[i][j1] + mc;
        }   
        else return grid[i][j1] + grid[i][j2] + mc;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        return f(0,0,m-1,grid);
    }
};











class Solution {
public:
    // Memo 
    // f(i,j1,j2) -> max cherrys from ith row robot 1 at j1 robot 2 at j2 -

    int f(int i, int j1, int j2, vector<vector<int>>& grid,vector<vector<vector<int>>> &dp) {

        if (i < 0 || i >= grid.size() || j1 < 0 || j1 >= grid[0].size() || j2 < 0 || j2 >= grid[0].size())  return 0;

        if (i == grid.size() - 1) {
            if (j1 == j2) return grid[i][j1];
            else return grid[i][j1] + grid[i][j2];
        }

        if(dp[i][j1][j2]!=-1) return dp[i][j1][j2]; // Memo 

        int mc = 0;

        mc = max(mc, f(i + 1, j1 - 1, j2 - 1, grid,dp));
        mc = max(mc, f(i + 1, j1 - 1, j2, grid,dp));
        mc = max(mc, f(i + 1, j1 - 1, j2 + 1, grid,dp));

        mc = max(mc, f(i + 1, j1, j2 - 1, grid,dp));
        mc = max(mc, f(i + 1, j1, j2, grid,dp));
        mc = max(mc, f(i + 1, j1, j2 + 1, grid,dp));

        mc = max(mc, f(i + 1, j1 + 1, j2 - 1, grid,dp));
        mc = max(mc, f(i + 1, j1 + 1, j2, grid,dp));
        mc = max(mc, f(i + 1, j1 + 1, j2 + 1, grid,dp));

        if (j1 == j2) {
            return dp[i][j1][j2] = grid[i][j1] + mc;
        } else
            return dp[i][j1][j2] = grid[i][j1] + grid[i][j2] + mc;
    }

    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

      // 3D Vector - 
        vector<vector<vector<int>>> dp(
            n, 
            vector<vector<int>>(
                m, 
                vector<int>(m, -1)
            )
        );

        return f(0, 0, m - 1, grid,dp);
    }
};

















class Solution {
public:
   // TABULATION DP 
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<vector<int>>> dp(
            n , vector<vector<int>>(m , vector<int>(m , 0)));
        // dp[i][j][k] ->  max cherrys start from row i , robot 1 at j , robot 2 at k

        for (int j = 0; j < m; j++) {
            for (int k = 0; k < m; k++) {
                if (j != k)
                    dp[n - 1][j][k] = grid[n - 1][j] + grid[n - 1][k];
                else
                    dp[n - 1][j][k] = grid[n - 1][j];
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = 0 ; j < m; j++) {
                for (int k = 0; k < m; k++) {
                     int mc=0;

                     if(j-1>=0 && k-1>=0) mc  = max(mc , dp[i+1][j-1][k-1]);
                     if(j-1>=0 ) mc  = max(mc , dp[i+1][j-1][k]);
                     if(j-1>=0 && k+1<m) mc  = max(mc , dp[i+1][j-1][k+1]);
                     if(k-1>=0) mc  = max(mc , dp[i+1][j][k-1]);
                     mc  = max(mc , dp[i+1][j][k]);
                     if( k+1<m) mc  = max(mc , dp[i+1][j][k+1]);
                     if(j+1<m && k-1>=0) mc  = max(mc , dp[i+1][j+1][k-1]);
                     if(j+1<m ) mc  = max(mc , dp[i+1][j+1][k]);
                     if(j+1<m && k+1<m) mc  = max(mc , dp[i+1][j+1][k+1]);

                     if(j==k) dp[i][j][k] = grid[i][j] + mc;

                     else{
                        dp[i][j][k] = grid[i][j] + grid[i][k] + mc;
                     }
                }
            }
        }

        return dp[0][0][m-1];
    }
};



















class Solution {
public:
    // SPACE OPTIMIZED TABULATION 
    int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        
        // SIRF NEXT ROW CHAYIYE TOH NEXT ROW KE SAARE J,K COMBINATIONS KO 2D MATRIX ME STORE KRLO m*m ki lol or what 
        vector<vector<int>> nextrow(m , vector<int> (m,0));

        for (int j = 0; j < m; j++) {
            for (int k = 0; k < m; k++) {
                if (j != k) nextrow[j][k] = grid[n - 1][j] + grid[n - 1][k];
                else nextrow[j][k] = grid[n - 1][j];
            }
        }

        for (int i = n - 2; i >= 0; i--) {
             vector<vector<int>> cur(m , vector<int> (m,0));

            for (int j = 0 ; j < m; j++) {
                for (int k = 0; k < m; k++) {
                     
                     int mc=0;

                     if(j-1>=0 && k-1>=0) mc  = max(mc , nextrow[j-1][k-1]);
                     if(j-1>=0 ) mc  = max(mc , nextrow[j-1][k]);
                     if(j-1>=0 && k+1<m) mc  = max(mc , nextrow[j-1][k+1]);
                     if(k-1>=0) mc  = max(mc , nextrow[j][k-1]);
                     mc  = max(mc , nextrow[j][k]);
                     if( k+1<m) mc  = max(mc , nextrow[j][k+1]);
                     if(j+1<m && k-1>=0) mc  = max(mc , nextrow[j+1][k-1]);
                     if(j+1<m ) mc  = max(mc , nextrow[j+1][k]);
                     if(j+1<m && k+1<m) mc  = max(mc , nextrow[j+1][k+1]);

                     if(j==k) cur[j][k] = grid[i][j] + mc;

                     else{
                        cur[j][k] = grid[i][j] + grid[i][k] + mc;
                     }
                }
            }

            nextrow = cur;
        }

        return nextrow[0][m-1];
    }
};
