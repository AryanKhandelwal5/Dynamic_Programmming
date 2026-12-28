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
