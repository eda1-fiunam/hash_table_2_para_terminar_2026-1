/* Copyright (C)
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * 2025 - francisco dot rodriguez at ingenieria dot unam dot edu
 */


// Versión para tipos compuestos.

#include <array>
#include <string>
#include <optional>
#include <iostream>

// Función hash genérica (no hacerle caso):
template<typename KeyType>
size_t hash_fn( const KeyType& key, size_t m )
{
   return std::hash<KeyType>{}( key ) % m;
}

// Función hash para enteros:
template<>
size_t hash_fn<int>( const int& key, size_t m )
{
   return key % m;
}

// Función hash para cadenas:
template<>
size_t hash_fn<std::string>( const std::string& key, size_t m )
{
   // terminar
}


enum eSlotStatus{ FREE, OCCUPIED, DELETED };


template<typename KeyType, typename ValueType>
struct EntryTable
{
   KeyType key;
   ValueType value;

   // indica el estado de la celda:
   eSlotStatus status{FREE};
};

template<typename KeyType, typename ValueType, unsigned SIZE>
class HashTable
{
   private:
      std::array<EntryTable<KeyType, ValueType>, SIZE> m_table;

      // es el número actual de elementos en la tabla:
      size_t m_len{0};

      // esta función privada la vamos a necesitar tanto para la búsqueda como para la
      // eliminación de elementos. Devuelve la posición en la tabla hash del elemento
      // en caso de existir uno; en caso contrario, no devuelve nada
      std::optional<size_t> contains( const KeyType& key ) const
      {
         // terminar
      }

   public:
      HashTable() = default;

      size_t len() const
      {
         return m_len;
      }

      bool is_full() const
      {
         return m_len == m_table.size();
      }

      bool insert( const KeyType& key, const ValueType& value )
      {
         // terminar
      }

      std::optional<ValueType> search( const KeyType& key ) const
      {
         auto pos = contains( key );

         if( pos.has_value() )
         {
            return m_table[ pos.value() ].value;
         }

         return std::nullopt;
      }

      // no podemos usar la palabra delete porque es una palabra reservada de C++
      bool erase( const KeyType& key )
      {
         // terminar
      }
};


// Empleados, productos, alumnos, facturas, etc:
struct Employee
{
   size_t id;
   std::string name;
   float salary;
};



int main()
{
   // mapa o array asociativo:
   HashTable<size_t, Employee, 10> employees;

    Employee emp1 = {101, "Alice",   50000.0};
    Employee emp2 = {202, "Bob",     60000.0};
    Employee emp3 = {303, "Charlie", 75000.0};

    employees.insert(emp1.id, emp1);
    employees.insert(emp2.id, emp2);
    employees.insert(emp3.id, emp3);
    std::cout << "Number of employees: " << employees.len() << "\n";


    // .search() devuelve un resultado tipo Employee; o nullopt en caso de no encontrar nada:
    std::cout << "Searching for 202: " << (employees.search( 202 ).has_value() == true ? "FOUND" : "NOT FOUND") << "\n";
    std::cout << "Searching for 101: " << (employees.search( 101 ).has_value() == true ? "FOUND" : "NOT FOUND") << "\n";
    std::cout << "Searching for 404: " << (employees.search( 404 ).has_value() == true ? "FOUND" : "NOT FOUND") << "\n";


    // obtener los datos asociados a la llave a veces tiene más sentido:
    auto result = employees.search( 303 );
    std::cout << "Searching for 303:\n";
    if( result.has_value() )
    {
       std::cout << "      ID: " << result.value().id << "\n";
       std::cout << "    Name: " << result.value().name << "\n";
       std::cout << "  Salary: " << result.value().salary << "\n";
    }
    else
    {
       std::cout << "Employee not found." << std::endl;
    }


    std::cout << "Erasing for 202: " << ( employees.erase( 202 ) ? "ERASED" : "NOT IN TABLE") << "\n";
    std::cout << "Number of employees: " << employees.len() << "\n";
    std::cout << "Erasing for 202: " << ( employees.erase( 202 ) ? "ERASED" : "NOT IN TABLE") << "\n";



    std::cout << "Inserting for 402: ";
    std::cout << ( employees.insert( 402, {402, "Dana", 70000.0} ) == true ? "INSERTED" : "DUPLICATED") << "\n";
    std::cout << "Number of employees: " << employees.len() << "\n";


    // podemos usar una variable en caso de obtener los datos de otro lado:
    Employee e( 402, "Dana", 70000.0 );
    std::cout << "Inserting for 402: " << ( employees.insert( 402, e ) == true ? "INSERTED" : "DUPLICATED") << "\n";
    std::cout << "Number of employees: " << employees.len() << "\n";


    size_t id = 505;
    std::string name = "Chuck";
    float salary = 68000.0;

    std::cout << "Inserting for " << id << ": ";
    std::cout << ( employees.insert( id, {id, name, salary} ) == true ? "INSERTED" : "DUPLICATED") << "\n";
    std::cout << "Number of employees: " << employees.len() << "\n";
}
