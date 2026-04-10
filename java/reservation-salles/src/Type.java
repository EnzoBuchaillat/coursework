/*
 * Type de salle de l'IUT :
 *  - PLATE   : salle sans machines, adaptee au TD uniquement
 *  - MACHINE : salle equipee de machines, adaptee au TP uniquement
 *  - HYBRIDE : salle polyvalente, adaptee au TD et au TP
 */
public enum Type {
    PLATE, MACHINE, HYBRIDE;

    public boolean isTD() {
        return this == PLATE || this == HYBRIDE;
    }

    public boolean isTP() {
        return this == MACHINE || this == HYBRIDE;
    }
}
