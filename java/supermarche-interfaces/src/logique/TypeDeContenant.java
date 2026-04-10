package logique;

public enum TypeDeContenant {
    PANIER(10000, false), PANIER_ROULANT(10000, false), CADDIE(20000, false);

    private final int volumeMax;
    private final Boolean peutRouler;

    private TypeDeContenant(int volumeMax, Boolean peutRouler) {
        this.volumeMax = volumeMax;
        this.peutRouler = peutRouler;
    }

    public int getVolumeMax() {
        return volumeMax;
    }

    public Boolean getPeutRouler() {
        return peutRouler;
    }
}
