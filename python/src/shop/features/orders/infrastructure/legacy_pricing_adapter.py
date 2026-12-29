from shop.legacy import price_calculator


class LegacyPricingAdapter:
    def unit_price_cents(self, sku: str) -> int:
        return price_calculator.unit_price_cents(sku)
