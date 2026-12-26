// petit_graphe.cpp
#include "NKGraph/NkGraphDocument.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::graph;

int main() {
    NkGraphDocument doc;
    uint32 g = doc.AddGraph("main");
    doc.SetRoot(g);
    NkNodeGraph &graph = doc.GraphAt(g);

    // Types (les seuls que l'API permet d'enregistrer)
    NkTypeId reel  = graph.RegisterType("reel");
    NkTypeId texte = graph.RegisterType("texte");
    NkTypeId exec  = graph.RegisterType("exec"); // contourne NkSocketFamily::Exec absent

    // Nœuds
    NkNodeId evenement = graph.AddNode("evenement", "evenement");
    graph.AddSocket(evenement, "apres", exec, NkSocketDir::Output);

    NkNodeId addition = graph.AddNode("addition", "addition");
    graph.AddSocket(addition, "A", reel, NkSocketDir::Input);
    graph.AddSocket(addition, "B", reel, NkSocketDir::Input);
    graph.AddSocket(addition, "resultat", reel, NkSocketDir::Output);
    // SetSocketDefault absent : A=2, B=3 codés en dur dans la boucle d'éval

    NkNodeId afficher = graph.AddNode("afficher", "afficher");
    graph.AddSocket(afficher, "avant", exec, NkSocketDir::Input);
    graph.AddSocket(afficher, "texte", texte, NkSocketDir::Input);

    // Connexions
    NkLinkError e1 = graph.Connect(evenement, "apres", afficher, "avant");
    NkLinkError e2 = graph.Connect(addition, "resultat", afficher, "texte");

    printf("Connect apres->avant    : %s\n", NkLinkErrorName(e1));
    printf("Connect resultat->texte : %s\n", NkLinkErrorName(e2));

    // Plan
    NkEvalPlan plan;
    NkPlanError pe = doc.BuildPlan(plan);
    printf("BuildPlan : %s ; etapes=%u\n", NkPlanErrorName(pe), plan.Size());

    // Boucle d'évaluation (la mienne)
    struct Out { float v[8]; Out(){ for(int i=0;i<8;++i) v[i]=0.f; } };
    NkVector<Out> outs;
    outs.Resize(plan.Size());
    float x = 0.f;

    for (uint32 s = 0; s < plan.Size(); ++s) {
        const NkEvalStep &st = plan.steps[s];
        const NkNode *node = doc.GraphAt(st.graph).Find(st.node);
        if (!node) continue;

        float in[8] = {0.f};
        for (uint32 i = 0; i < (uint32)st.inputs.Size() && i < 8; ++i) {
            const NkEvalInput &ei = st.inputs[i];
            float v = 0.f;
            if (ei.srcStep != NK_EVAL_NO_SOURCE && ei.srcStep < plan.Size()) {
                if (ei.srcSocket >= 0 && ei.srcSocket < 8)
                    v = outs[ei.srcStep].v[ei.srcSocket];
            } else if (st.node == addition) {
                if (ei.dstSocket == 0) v = 2.f;      // défaut A
                else if (ei.dstSocket == 1) v = 3.f; // défaut B
            }
            if (ei.dstSocket >= 0 && ei.dstSocket < 8) in[ei.dstSocket] = v;
        }

        if (node->type == NkString("addition"))
            outs[s].v[2] = in[0] + in[1];   // resultat
        else if (node->type == NkString("afficher"))
            x = in[1];                       // texte
    }

    printf("through the graph : x = %.4f\n", x);
    printf("the node alone    : y = %.4f\n", 2.f + 3.f);

    return 0;
}