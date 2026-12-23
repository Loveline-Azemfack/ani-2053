#include "D:/Projets/Rihen/Nkentseu/Kernel/Runtime/NKGraph/src/NKGraph/NkGraphDocument.h"

#include <iostream>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::graph;

float32 LireEntree(
    const NkNodeGraph &graph,
    const NkEvalStep &step,
    const char *nom,
    const std::vector<float32> &valeurs)
{
    const NkNode *node = graph.Find(step.node);

    if (node == nullptr)
        return 0.0f;

    for (const NkEvalInput &input : step.inputs)
    {
        if (input.dstSocket >= node->sockets.Size())
            continue;

        const NkSocket &socket = node->sockets[input.dstSocket];

        if (socket.name != nom)
            continue;

        if (input.srcStep != NK_EVAL_NO_SOURCE)
        {
            if (input.srcStep < valeurs.size())
                return valeurs[input.srcStep];

            return 0.0f;
        }

        const NkGraphValue *defaut =
            graph.SocketDefault(step.node, nom, NkSocketDir::Input);

        if (defaut != nullptr && !defaut->numbers.IsEmpty())
            return defaut->numbers[0];

        return 0.0f;
    }

    return 0.0f;
}

int main()
{
    NkGraphDocument document;

    uint32 graphId = document.AddGraph("graphe");
    document.SetRoot(graphId);

    NkNodeGraph &graph = document.GraphAt(graphId);

    NkTypeId reel = graph.RegisterType("reel");
    NkTypeId texte = graph.RegisterType("texte");

    NkNodeId evenement = graph.AddNode("evenement");
    NkNodeId addition = graph.AddNode("addition");
    NkNodeId afficher = graph.AddNode("afficher");

    graph.AddSocket(
        evenement, "apres", reel,
        NkSocketDir::Output, NkSocketFamily::Exec);

    graph.AddSocket(
        addition, "A", reel,
        NkSocketDir::Input);

    graph.AddSocket(
        addition, "B", reel,
        NkSocketDir::Input);

    graph.AddSocket(
        addition, "resultat", reel,
        NkSocketDir::Output);

    graph.SetSocketDefault(
        addition, "A", NkSocketDir::Input,
        NkValueReal(reel, 2.0f));

    graph.SetSocketDefault(
        addition, "B", NkSocketDir::Input,
        NkValueReal(reel, 3.0f));

    graph.AddSocket(
        afficher, "avant", reel,
        NkSocketDir::Input, NkSocketFamily::Exec);

    graph.AddSocket(
        afficher, "texte", texte,
        NkSocketDir::Input);

    // Autorisation de la conversion reel vers texte.
    graph.AllowConversion(reel, texte);

    // Connexions.
    NkLinkError lienExecution = graph.Connect(
        evenement, "apres", afficher, "avant");

    NkLinkError lienDonnee = graph.Connect(
        addition, "resultat", afficher, "texte");

    std::cout << "Connect execution : "
              << NkLinkErrorName(lienExecution) << '\n';

    std::cout << "Connect donnee : "
              << NkLinkErrorName(lienDonnee) << '\n';

    // Construction du plan.
    NkEvalPlan plan;
    NkPlanError erreurPlan = document.BuildPlan(plan);

    std::cout << "BuildPlan : "
              << NkPlanErrorName(erreurPlan) << '\n';

    std::cout << "Nombre d'etapes : "
              << plan.Size() << '\n';

    // Evaluation simple du graphe.
    std::vector<float32> valeurs;

    for (const NkEvalStep &step : plan.steps)
    {
        const NkNode *node = graph.Find(step.node);

        if (node == nullptr)
        {
            valeurs.push_back(0.0f);
            continue;
        }

        if (node->type == "addition")
        {
            float32 a = LireEntree(
                graph, step, "A", valeurs);

            float32 b = LireEntree(
                graph, step, "B", valeurs);

            valeurs.push_back(a + b);
        }
        else if (node->type == "afficher")
        {
            float32 resultat = LireEntree(
                graph, step, "texte", valeurs);

            valeurs.push_back(resultat);
        }
        else
        {
            valeurs.push_back(0.0f);
        }
    }

    float32 resultatGraphe = 0.0f;

    if (!valeurs.empty())
        resultatGraphe = valeurs.back();

    // Calcul de l'addition sans passer par le graphe.
    const NkGraphValue *valeurA =
        graph.SocketDefault(addition, "A", NkSocketDir::Input);

    const NkGraphValue *valeurB =
        graph.SocketDefault(addition, "B", NkSocketDir::Input);

    float32 resultatSeul = 0.0f;

    if (valeurA != nullptr && valeurB != nullptr)
        resultatSeul = valeurA->numbers[0] + valeurB->numbers[0];

    std::cout << "\npar le graphe : "
              << resultatGraphe << '\n';

    std::cout << "noeud seul : "
              << resultatSeul << '\n';

    if (resultatGraphe != resultatSeul)
    {
        std::cout << "DIFFERENCE DETECTEE\n";
    }
    else
    {
        std::cout << "RESULTATS IDENTIQUES\n";
    }

    return 0;
}