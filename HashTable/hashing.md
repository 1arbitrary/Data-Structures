# Hashing Functions

A hash function takes a key and converts it into an index in a hash table. The goal is to distribute keys across the available slots while keeping the calculation simple and fast.

## 1. Division (Modulo) Method

This is one of the simplest hashing methods. We divide the key by the table size and use the remainder as the index.

**Formula:**

`index = key % table_size`

**Example:**

Suppose the key is `43` and the table has `10` slots.

`43 % 10 = 3`

The key is therefore mapped to index `3`.

This method is simple and fast. However, the choice of table size matters. Prime numbers are often preferred to reduce patterns in the resulting indices.

## 2. Mid-Square Method

In this method, we square the key and extract some digits from the middle of the result. These digits are then used to calculate the table index.

**Example:**

- Key: `24`
- Square: `24 × 24 = 576`
- Extract the middle digit: `7`

The resulting hash value is `7`.

The idea is that squaring mixes the digits of the key, while extracting the middle digits helps avoid depending only on the beginning or end of the key.

## 3. Folding Method

The folding method divides a key into smaller groups, combines those groups, and uses the result to calculate the table index.

**Example:**

Suppose the key is `123456789`. Divide it into groups of three digits:

- `123`
- `456`
- `789`

Add the groups:

`123 + 456 + 789 = 1368`

For a table with 10 slots:

`1368 % 10 = 8`

The key is mapped to index `8`.

Folding is particularly useful for long numeric keys because it uses multiple parts of the key rather than relying on just one section.

## 4. Collisions

A collision occurs when two different keys produce the same hash index.

For example:

`23 % 10 = 3`

`43 % 10 = 3`

Both keys map to index `3`.

Hash tables handle collisions using techniques such as:

- Separate Chaining
- Linear Probing
- Quadratic Probing
- Double Hashing

No single hashing method is ideal for every situation. A good hash function should be quick to calculate and distribute keys reasonably evenly across the table.