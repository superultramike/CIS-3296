package edu.temple.cis.paystation;

import java.util.Calendar;

// On weekdays use progressive rate
// on weekends use linear1 rate
public class Alternate1 implements RateStrategy {
    private Linear1 linear1 = new Linear1();
    private Progressive progressive = new Progressive();

    @Override
    public int calculateTime(int insertedSoFar) {
        int timeBought = 0;

        // THIS ERROR NEEDS TO HAVE CORRECT IMPORTS IN MAIN TO USE
        int day = Main.calendar.get(Calendar.DAY_OF_WEEK);

        if(day == Calendar.SATURDAY || day == Calendar.SUNDAY) {
            timeBought = linear1.calculateTime(insertedSoFar);
            return timeBought;
        } else {
            timeBought = progressive.calculateTime(insertedSoFar);
            return timeBought;
        }
    }
}
