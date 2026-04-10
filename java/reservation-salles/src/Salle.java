/*
 * Salle : represente une salle de cours avec son type, son numero et un planning
 * d'occupation horaire (de 8h a 19h inclus, soit 12 creneaux).
 */
public class Salle {

    public static final int HEURE_DEBUT = 8;
    public static final int HEURE_FIN = 19;
    public static final int NB_CRENEAUX = HEURE_FIN - HEURE_DEBUT + 1;

    private final Type type;
    private final String numero;
    private final String[] planning;

    public Salle(Type type, String numero) {
        this.type = type;
        this.numero = numero;
        this.planning = new String[NB_CRENEAUX];
        for (int i = 0; i < NB_CRENEAUX; i++) {
            this.planning[i] = "";
        }
    }

    public Type getType() {
        return type;
    }

    public String getNumero() {
        return numero;
    }

    /** Retourne l'index interne du creneau pour une heure donnee. */
    private int indexCreneau(int horaire) {
        return horaire - HEURE_DEBUT;
    }

    /** Retourne true si la salle est libre au creneau donne. */
    public boolean estDisponible(int horaire) throws HoraireIncorrect {
        verifierHoraire(horaire);
        return planning[indexCreneau(horaire)].isEmpty();
    }

    /** Retourne le nom du cours a l'horaire donne, ou null si aucun cours. */
    public String getCours(int horaire) throws HoraireIncorrect {
        verifierHoraire(horaire);
        String cours = planning[indexCreneau(horaire)];
        return cours.isEmpty() ? null : cours;
    }

    /** Reserve la salle a l'horaire donne pour le cours specifie.
     *  Lance SalleOccupee si la salle est deja prise a cet horaire. */
    public void reserver(int horaire, String cours) throws HoraireIncorrect, SalleOccupee {
        verifierHoraire(horaire);
        if (!planning[indexCreneau(horaire)].isEmpty()) {
            throw new SalleOccupee("Salle " + numero + " deja occupee a " + horaire + "h");
        }
        planning[indexCreneau(horaire)] = cours;
    }

    /** Libere le creneau horaire donne. */
    public void liberer(int horaire) throws HoraireIncorrect {
        verifierHoraire(horaire);
        planning[indexCreneau(horaire)] = "";
    }

    private void verifierHoraire(int horaire) throws HoraireIncorrect {
        if (horaire < HEURE_DEBUT || horaire > HEURE_FIN) {
            throw new HoraireIncorrect("Horaire hors limites : " + horaire
                    + " (attendu entre " + HEURE_DEBUT + " et " + HEURE_FIN + ")");
        }
    }

    @Override
    public String toString() {
        return "Salle " + numero + " (" + type + ")";
    }
}
