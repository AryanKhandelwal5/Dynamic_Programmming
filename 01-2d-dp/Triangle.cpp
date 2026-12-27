class Solution {
public:
    // Tabulation SPACE OPTIMIZED - 
    int minimumTotal(vector<vector<int>>& triangle) {

        vector<int> nextrow(triangle.size() , 0);
        
        for(int j=0;j<triangle.size();j++){  // last row will have triangle.size() columns
             nextrow[j] = triangle[triangle.size()-1][j]; 
        }

        for(int i=triangle.size()-2 ; i>=0 ;i--){
            vector<int> cur(triangle.size(),0);
            for(int j=0;j<=i;j++){
                cur[j] = triangle[i][j] + min(nextrow[j] , nextrow[j+1]);
            }

            nextrow = cur;
        }

        return nextrow[0];
    }
};  
