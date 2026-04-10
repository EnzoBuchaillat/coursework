package donnees;

import organisation.Contenant;

public abstract class Clients {
    protected double argent;
    protected Contenant contenant;
    protected final int patience;
    protected final double peutPorter;

    public Clients(double argent, int patience, double peutPorter) {
        this.argent = argent;
        this.patience = patience;
        this.peutPorter = peutPorter;
    }

    public double getArgent() {
        return argent;
    }

    public void setArgent(double argent) {
        this.argent = argent;
    }

    public Contenant getContenant() {
        return contenant;
    }

    public void setContenant(Contenant contenant) {
        this.contenant = contenant;
    }

    public int getPatience() {
        return patience;
    }

    public double getPeutPorter() {
        return peutPorter;
    }
}
