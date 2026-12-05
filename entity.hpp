#pragma once
#include "grid.hpp"



#include <string>
#include <vector>



namespace snake {

    class Entity {

        protected:
            char symbol;

        public:
            explicit Entity(char symbol);
            virtual ~Entity();

            virtual std::string get_name() const ;
            virtual void draw(Grid<char>& g) const;
            virtual bool occupies(Pos p) const;
            char get_symbol() const;
    };



    // ----------- WALL ------------------------
    class Wall : public Entity {

        std::vector<Pos> cells;

    public:
        Wall(int w, int h);
        std::string get_name() const;
        void draw(Grid<char>& g) const;
        bool occupies(Pos p) const;
    };



    // ----------- APPLe ------------------------

    class Apple : public Entity {

        Pos pos;

    public:
        Apple(Pos p, char glyph = '*');

        virtual int value() const;
        Pos get_pos() const;

        std::string get_name() const;
        void draw(Grid<char>& g) const;
        bool occupies(Pos p) const;
    };

    // ----------- GOLDEN APPLE ------------------------

    class GoldenApple : public Apple {
        public:
            explicit GoldenApple(Pos p);
            int value() const;
            std::string get_name() const;
    };
}




