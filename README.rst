A constexpr JSON Minifier
=========================

This header-only project solves a niche but foal goal: embed textual JSON data
in your C++ source, using a dense storage in the binary but an easy to maintain
storage in source.

It's a C++20, single-header project that leverage compile-time evaluation and
literal type classes.

Small example:

.. code-block:: c++

    // Example from https://en.wikipedia.org/wiki/JSON
    constexpr const char json_data[] = R"(
    {
      "first_name": "John",
      "last_name": "Smith",
      "is_alive": true,
      "age": 27,
      "address": {
        "street_address": "21 2nd Street",
        "city": "New York",
        "state": "NY",
        "postal_code": "10021-3100"
      },
      "phone_numbers": [
        {
          "type": "home",
          "number": "212 555-1234"
        },
        {
          "type": "office",
          "number": "646 555-4567"
        }
      ],
      "children": [
        "Catherine",
        "Thomas",
        "Trevor"
      ],
      "spouse": null
    })";

    constexpr auto minified_json_data = json_minifier::minifier<json_data>();

In the above, the JSON textual representation is easy to maintain, but the
actual in-binary storage is equivalent to

.. code-block:: c++

    R"({"first_name":"John","last_name":"Smith","is_alive":true,"age":27,"address":{"street_address":"21 2nd Street","city":"New York","state":"NY","postal_code":"10021-3100"},"phone_numbers":[{"type":"home","number":"212 555-1234"},{"type":"office","number":"646 555-4567"}],"children":["Catherine","Thomas","Trevor"],"spouse":null})"

This saves a hundrer of bytes in binary size, with no compromise on
maintainability—we still pay for some extra compile time, but the underlying
algorithm is linear in the size of the input JSON string.



