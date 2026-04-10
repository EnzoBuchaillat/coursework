package donnees;

public class Retraite extends Clients {

    public Retraite(double argent, int patience, double peutPorter) {
        super(argent, patience, peutPorter);
        if(peutPorter > 10000 ||argent > 200){
            throw new IllegalArgumentException();
        }
    }
}
