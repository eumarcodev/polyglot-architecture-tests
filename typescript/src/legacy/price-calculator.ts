export function unitPriceCents(sku: string): number {
  return sku === "BOOK" ? 3000 : 1000;
}
