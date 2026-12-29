pub fn unit_price_cents(sku: &str) -> u64 {
    if sku == "BOOK" { 3000 } else { 1000 }
}
