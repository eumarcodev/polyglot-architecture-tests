use orders_application::Pricing;

pub struct LegacyPricing;

impl Pricing for LegacyPricing {
    fn unit_price_cents(&self, sku: &str) -> u64 {
        legacy::unit_price_cents(sku)
    }
}
