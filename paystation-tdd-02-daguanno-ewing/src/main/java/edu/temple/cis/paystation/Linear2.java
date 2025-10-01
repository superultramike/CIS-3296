package edu.temple.cis.paystation;

public class Linear2 implements RateStrategy {
    // 5c buys 1 minute
    @Override
    public int calculateTime(int insertedSoFar) {
        return insertedSoFar / 5;
    }
}
