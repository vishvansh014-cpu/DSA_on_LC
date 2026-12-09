class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        int children = numChildren + 1; // Including Bob
        int adults = numAdults;
        int time = 0;
        
        while (true) {
            int c_served = min(8, children);
            int a_served = min(4, adults);
            
            children -= c_served;
            adults -= a_served;
            
            int leftover = 12 - (c_served + a_served);
            if (leftover > 0 && children > 0) {
                int extra_c = min(leftover, children);
                children -= extra_c;
                leftover -= extra_c;
            }
            if (leftover > 0 && adults > 0) {
                adults -= min(leftover, adults);
            }
            
            if (children == 0) {
                return time;
            }
            
            time += 5;
        } // <-- Added missing closing brace for the while loop
    }
};