from shop.legacy import price_calculator


def quote_price(sku: str) -> int:
    return price_calculator.unit_price_cents(sku)
