//
// Created by awing on 09/05/2026.
//
/**
 * @file Node.h
 * @ingroup grafcet
 * @brief Représentation d'un noeud du grafcet
 */
#ifndef TEAM2026_NODE_H
#define TEAM2026_NODE_H
#if !GRAFCET_DYNAMIC_FAMILY
#ifndef GRAFCET_FAMILY_SIZE
#define GRAFCET_FAMILY_SIZE 10
#endif
#endif

#if GRAFCET_DYNAMIC_FAMILY
#include <vector>
#else
#include <array>
#include <stdexcept>
#endif
#include <string>

namespace Grafcet {
    class StateMachine;

    /**
     * @class Node
     * @brief Représente un noeud dans le graphcet
     * Un noeud peut être un noeud d'action ou un noeud de transition. Il contient
     * une liste de parent & d'enfant afin de pouvoir parcourir le graphe,
     */
    class Node {
    public:
        Node() = default;
        /**
         *
         * @param parents Une liste de parents pour le noeud
         * @param children Une liste d'enfants pour le noeud
         */
        explicit Node(const auto &parents, const auto &children = {}) : parent(parents), children(children) {}
        virtual ~Node() = default;
        /// @brief vérifie si le noeud est activé
        virtual bool enabled() = 0;
        /// @brief action à réaliser lorsque le noeud est actif
        virtual void action() = 0;

        /**
         * @brief attache un enfant au noeud
         * @param child
         */
        constexpr void addChild(Node *child) {
#if GRAFCET_DYNAMIC_FAMILY
            this->children.push_back(child);
            child->parent.push_back(this);
#else
            if (const auto childrenSize = children.size(); childrenSize >= children.max_size()) {
                throw std::out_of_range("Node::addChild");
            }
            if (const auto parentSize = parent.size(); parentSize >= parent.max_size()) {
                throw std::out_of_range("Node::addChild");
            }
            this->children[this->children.size()] = child;
            child->parent[child->parent.size()] = this;
#endif
        }

        /**
         * @brief retourne la liste des enfants
         * @return la liste des enfants
         */
        [[nodiscard]] auto getChildren() const { return children; }

        std::string name = "Node";
        /// true si le noeud est une transition, false sinon
        bool isTransition = false;
        /// true si le noeud est synchronisant
        bool synchronize = false;
        /// true si le noeud est actif
        bool active = false;
        /// pointeur vers un contexte qui peut être utilisé pour accéder à des éléments externes
        void* context = nullptr;
    protected:
#if GRAFCET_DYNAMIC_FAMILY
        /// Liste des nœuds parents
        std::vector<Node*> parent;
        /// Liste des nœuds enfants
        std::vector<Node*> children;
#else
        /// Liste des nœuds parents
        std::array<Node*, GRAFCET_FAMILY_SIZE> parent = {};
        /// Liste des nœuds enfants
        std::array<Node*, GRAFCET_FAMILY_SIZE> children = {};
#endif

        friend StateMachine;
    };
}
#endif //TEAM2026_NODE_H
