package edu.temple.cis.c3238.banksim;


public class TestThread implements Runnable {

    private final Bank myBank;
    

    public TestThread(Bank myBank) {
        this.myBank = myBank;
    }

    //@Override
    public void run() {
        
        myBank.test();
              
    }
}
