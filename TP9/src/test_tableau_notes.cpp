#include "tableau_notes.hpp"

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

int main()
{
    // Construction
    TableauNotes a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    // Construction par copie
    TableauNotes b = a;
    b[0] = 20.0;
    assert(a[0] == 12.0);
    assert(b[0] == 20.0);

    // Affectation par copie
    TableauNotes c{2};
    c = a;
    assert(c.taille() == 3);
    assert(c[1] == 15.0);

    // Auto-affectation par copie
    c = c;
    assert(c.taille() == 3);
    assert(c[2] == 9.0);

    // Construction par déplacement
    TableauNotes d = std::move(b);
    assert(d.taille() == 3);
    assert(b.taille() == 0);

    // Affectation par déplacement
    TableauNotes e{1};
    e = std::move(c);
    assert(e.taille() == 3);
    assert(e[1] == 15.0);
    assert(c.taille() == 0);

    // Auto-affectation par déplacement
    e = std::move(e);
    assert(e.taille() == 3);
    assert(e[0] == 12.0);

    // Destruction d'un objet déplacé
    {
        TableauNotes f{5};
        TableauNotes g = std::move(f);
        assert(g.taille() == 5);
        assert(f.taille() == 0);
    }

    // Vector avec réallocations
    std::vector<TableauNotes> tableaux;

    for (int i = 0; i < 100; ++i) {
        tableaux.push_back(TableauNotes{10});
    }

    assert(tableaux.size() == 100);

    return 0;
}
