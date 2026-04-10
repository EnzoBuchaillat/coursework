package donnees;

public class Adulte  extends Clients {

    public Adulte(double argent, int patience, double peutPorter) {
        super(argent, patience, peutPorter);
        if(peutPorter < 5000) {
            throw new IllegalArgumentException();
        }
    }

}
