/*
 * Demonstration de hierarchie de classes avec interfaces.
 *
 * Hierarchie : Animal -> Mammifere -> { Chien, Homme }
 * Interfaces : Deplacement (seDeplacer) et Raisonnement (reflechir)
 *
 * Chien et Homme implementent les deux interfaces, Mammifere n'en implemente aucune.
 * Le main demontre le polymorphisme et le downcasting securise via instanceof.
 */
public class Main {
    public static void main(String[] args) {

        Animal[] animaux = new Animal[3];
        animaux[0] = new Mammifere("Baleine");
        animaux[1] = new Chien("Rex");
        animaux[2] = new Homme("Bob");

        System.out.println("=== Polymorphisme : parcours du tableau d'Animaux ===\n");
        for (Animal a : animaux) {
            System.out.println(a);

            /* On verifie a l'execution si l'animal peut se deplacer. */
            if (a instanceof Deplacement) {
                ((Deplacement) a).seDeplacer();
            }

            /* Idem pour le raisonnement. */
            if (a instanceof Raisonnement) {
                ((Raisonnement) a).reflechir();
            }
            System.out.println("-------------------------");
        }

        /* Typage par l'interface : on ne s'interesse qu'a la capacite de se deplacer. */
        System.out.println("\n=== Typage par l'interface Deplacement ===");
        Deplacement[] deplaceurs = { new Chien("Milou"), new Homme("Alice") };
        for (Deplacement d : deplaceurs) {
            d.seDeplacer();
        }

        System.out.println("\n=== Typage par l'interface Raisonnement ===");
        Raisonnement[] penseurs = { new Chien("Lassie"), new Homme("Charlie") };
        for (Raisonnement r : penseurs) {
            r.reflechir();
        }
    }
}
