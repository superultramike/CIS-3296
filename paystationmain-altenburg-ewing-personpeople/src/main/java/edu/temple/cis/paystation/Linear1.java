package edu.temple.cis.paystation;

public class Linear1 implements RateStrategy {
    // 5c buys 2 minutes
    public int calculateTime(int insertedSoFar) {
        return (insertedSoFar * 2) / 5;
    }
}
