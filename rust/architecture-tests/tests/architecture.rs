use std::collections::BTreeSet;

use cargo_metadata::{DependencyKind, MetadataCommand, Package};

const ADAPTER: &str = "orders-legacy-adapter";

struct Member {
    package: Package,
    feature: Option<String>,
    layer: Option<String>,
    shared: bool,
}

impl Member {
    fn dependencies(&self) -> impl Iterator<Item = &str> {
        self.package
            .dependencies
            .iter()
            .filter(|dependency| dependency.kind != DependencyKind::Development)
            .map(|dependency| dependency.name.as_str())
    }
}

fn members() -> Vec<Member> {
    let metadata = MetadataCommand::new()
        .no_deps()
        .exec()
        .expect("cargo metadata failed");
    let features = metadata.workspace_root.join("features");
    let shared = metadata.workspace_root.join("shared");

    metadata
        .packages
        .into_iter()
        .map(|package| {
            // features/<feature>/<layer>/Cargo.toml
            let mut path = package
                .manifest_path
                .strip_prefix(&features)
                .into_iter()
                .flat_map(|path| path.components())
                .map(|component| component.to_string());
            let (feature, layer) = (path.next(), path.next());
            let shared = package.manifest_path.starts_with(&shared);
            Member {
                package,
                feature,
                layer,
                shared,
            }
        })
        .collect()
}

fn assert_no_violations(rule: &str, violations: Vec<String>) {
    assert!(
        violations.is_empty(),
        "ARCH VIOLATION [{rule}] {}",
        violations.join(", ")
    );
}

#[test]
fn domain_is_pure() {
    let members = members();
    let domains: Vec<_> = members
        .iter()
        .filter(|m| m.layer.as_deref() == Some("domain"))
        .collect();
    assert!(!domains.is_empty(), "no domain crate found");

    // The allow-list is empty: a domain crate has no dependencies at all.
    let violations = domains
        .iter()
        .flat_map(|m| {
            m.dependencies()
                .map(|d| format!("{} -> {d}", m.package.name))
        })
        .collect();

    assert_no_violations("domain-is-pure", violations);
}

#[test]
fn features_are_isolated() {
    let members = members();
    let features: BTreeSet<_> = members
        .iter()
        .filter_map(|m| m.feature.as_deref())
        .collect();
    assert!(features.len() > 1, "expected at least two features");

    let feature_of = |name: &str| {
        members
            .iter()
            .find(|m| m.package.name.as_str() == name)
            .and_then(|m| m.feature.as_deref())
    };
    let mut violations = Vec::new();
    for member in members.iter().filter(|m| m.feature.is_some() || m.shared) {
        for dependency in member.dependencies() {
            if feature_of(dependency).is_some_and(|other| Some(other) != member.feature.as_deref())
            {
                violations.push(format!("{} -> {dependency}", member.package.name));
            }
        }
    }

    assert_no_violations("features-are-isolated", violations);
}

#[test]
fn legacy_only_through_adapter() {
    let members = members();
    let users: Vec<_> = members
        .iter()
        .filter(|m| m.dependencies().any(|d| d == "legacy"))
        .map(|m| m.package.name.to_string())
        .collect();
    assert!(
        users.iter().any(|name| name == ADAPTER),
        "{ADAPTER} no longer uses legacy"
    );

    let violations = users
        .into_iter()
        .filter(|name| name != ADAPTER)
        .map(|name| format!("{name} -> legacy"))
        .collect();

    assert_no_violations("legacy-only-through-adapter", violations);
}
