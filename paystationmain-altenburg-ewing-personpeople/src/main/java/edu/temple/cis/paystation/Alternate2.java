package edu.temple.cis.paystation;

// On weekdays use linear1 rate
// On weekends it's free

import java.util.Calendar;

public class Alternate2 implements RateStrategy {
    private Linear1 linear1 = new Linear1();

    @Override
    public int calculateTime(int insertedSoFar) {
        // THIS ERROR NEEDS TO HAVE CORRECT IMPORTS IN MAIN TO USE
        int day = Main.calendar.get(Calendar.DAY_OF_WEEK);

        if(day == Calendar.SATURDAY || day == Calendar.SUNDAY) {
            return 0;
        } else {
            return linear1.calculateTime(insertedSoFar);
        }
    }
}
