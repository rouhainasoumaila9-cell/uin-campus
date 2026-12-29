#ifndef TABLEAU_NOTES_HPP
#define TABLEAU_NOTES_HPP

#include <algorithm>
#include <cstddef>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t taille)
        : taille_(taille),
          notes_(taille > 0 ? new double[taille]{} : nullptr)
    {
    }

    ~TableauNotes()
    {
        delete[] notes_;
    }

    TableauNotes(const TableauNotes& autre)
        : taille_(autre.taille_),
          notes_(taille_ > 0 ? new double[taille_] : nullptr)
    {
        if (taille_ > 0) {
            std::copy(autre.notes_, autre.notes_ + taille_, notes_);
        }
    }

    // Déplacement sans noexcept pour l'expérience C.2
    friend void swap(TableauNotes& a, TableauNotes& b) noexcept
    {
        using std::swap;
        swap(a.taille_, b.taille_);
        swap(a.notes_, b.notes_);
    }

    TableauNotes& operator=(TableauNotes autre)
    {
        swap(*this, autre);
        return *this;
    }

    double& operator[](std::size_t i)
    {
        return notes_[i];
    }

    const double& operator[](std::size_t i) const
    {
        return notes_[i];
    }

    std::size_t taille() const noexcept
    {
        return taille_;
    }

private:
    std::size_t taille_;
    double* notes_;
};

#endif

