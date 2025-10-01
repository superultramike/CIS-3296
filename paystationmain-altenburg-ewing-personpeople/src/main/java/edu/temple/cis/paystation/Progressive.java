package edu.temple.cis.paystation;

public class Progressive implements RateStrategy {
    public int calculateTime(int insertedSoFar) {
        int timeBought = 0;
        // Less than 1 hour
        if(insertedSoFar < 150) {
            timeBought = (insertedSoFar * 2) / 5;
        }
        // 1 to 2 hours
        else if (insertedSoFar < 350) {
            timeBought = ((insertedSoFar - 150) *3) / 10 + 60;
        }
        // Greater than 2 hours
        else {
            timeBought = ((insertedSoFar - 350) / 5) + 120;
        }
        return timeBought;
    }
}
