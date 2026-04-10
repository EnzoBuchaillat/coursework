package donnees;

public class Enfant extends Clients {

    public Enfant(double argent, int patience, double peutPorter) {
        super(argent, patience, peutPorter);
        if(peutPorter > 5000 || argent > 15 || patience > 100) {
            throw new IllegalArgumentException();
        }
    }
}
