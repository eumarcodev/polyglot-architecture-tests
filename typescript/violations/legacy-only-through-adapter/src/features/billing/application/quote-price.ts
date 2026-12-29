import { unitPriceCents } from "../../../legacy/price-calculator";

export function quotePrice(sku: string): number {
  return unitPriceCents(sku);
}
