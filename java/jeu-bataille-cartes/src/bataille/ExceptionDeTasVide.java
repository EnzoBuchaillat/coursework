package bataille;

public class ExceptionDeTasVide extends Exception {
    private Joueur joueur;

    public ExceptionDeTasVide(String message) {
        super(message);
    }

    public ExceptionDeTasVide(String message, Joueur joueur) {
        super(message);
        this.joueur = joueur;
    }

    public Joueur getJoueur() {
        return joueur;
    }
}
